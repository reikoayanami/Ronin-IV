/* RKO (24/11/26 19:23) — T8.27 (A): «Salir del port» DESDE EL MANDO con el menú de entrenamiento DE VERDAD (entreno_menu.cpp, em_*) enganchado a
 * entrada_sdl (la pausa, los atajos y la navegación de verdad) y un mando VIRTUAL de SDL que pulsa como una persona (cada pulsación,
 * ≈ 100 ms; las vueltas de la pausa son de ≈ 5 ms). Sin ventana, sin GPU y sin ImGui (em_nav no dibuja); el asistente y la salida de
 * sonido, de pega (como test_entreno_menu). Cada modo es un proceso: salir es exit(0) desde el oyente de la pausa, como interfaz.cpp.
 * Uso: test_menu_mando CARPETA MODO   (la carpeta lleva el mandos.ini y el entreno.ini de la prueba; nunca ~/.config).
 * MODOS (cada uno, un proceso; «sale» = exit(0) desde la pausa con em_salir_pedido, como interfaz.cpp):
 *   fila          toque de Back (el menú abre con el foco en «Salir del port», la fila de arriba) → A (arma) → A: sale.
 *   fila_vuelta   toque de Back → RB (otra pestaña) → abajo (1.ª fila) → arriba (otra vez la de arriba) → A → B (no: el menú sigue) → A → A: sale.
 *   fila_no       toque de Back → A → B (no) → toque de Back (cierra y sigue): NO sale; el juego sigue.
 *   mantener      Back+Start mantenidos (Back antes) ≈ 2,5 s jugando: la pregunta sola → se sueltan (Back antes que Start) → A: sale. START
 *                 nunca llega al juego y el menú completo no se abre.
 *   mantener_no   lo mismo, y B: la pregunta se cierra y el juego SIGUE solo (la pausa la puso el atajo); ni sale ni llega START al juego.
 *   corto         Back+Start 0,5 s y soltar (y otra vez 1,5 s): ni pausa, ni pregunta, ni menú (el toque de Back no salta), ni START al juego.
 *   mantener_menu con el menú abierto (toque de Back) y el foco en una fila: Back+Start ≈ 2,5 s → la fila de arriba armada, el menú abierto todo el
 *                 rato (START con Back no lo cierra) → A: sale. */
#include "entreno.h"
#include "sobre.h"
#include "textos.h"

extern "C" {
#include "entrada_sdl.h"
}

#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <string>
#include <vector>

#include <sys/stat.h>

/* ------------------------------------------------------------------ de pega (como test_entreno_menu) ---- */
extern "C" struct ImFont* iz_fuente(void) { return nullptr; }
extern "C" float iz_fuente_px(void) { return 13.f; }
extern "C" void ea_dibujar(const SobreMarco*) {}
extern "C" int ea_nav(uint32_t) { return 0; }
extern "C" int ea_capturando(void) { return 0; }
extern "C" uint32_t ea_cambios(void) { return 0; }
extern "C" void au_volumen(int, int) {}
extern "C" void au_silencio(int) {}
extern "C" void au_sin_hueco(int) {}
extern "C" void au_volumen_efectos(int) {}
extern "C" void au_salida_mono(int) {}
extern "C" int au_abierta(void) { return 1; }

namespace {

uint32_t frame;
uint32_t motor[4];
GcPad P[4];
SDL_Joystick* vj;
std::string modo;
int tic;      /* vueltas de la pausa (≈ 5 ms cada una) */
int pausas;   /* pausas empezadas */
int fallos;
bool start_al_juego; /* START ha llegado al juego en algún frame */
bool menu_cerrado_en_pausa; /* mantener_menu: el menú se cerró en algún momento */

#define FALLO(...)                                                    \
    do {                                                              \
        fallos++;                                                     \
        std::fprintf(stderr, "test_menu_mando %s: FALLO: ", modo.c_str()); \
        std::fprintf(stderr, __VA_ARGS__);                            \
        std::fputc('\n', stderr);                                     \
    } while (0)

/* un guion: en la vuelta t de la pausa n (1, 2…), el botón b pasa a v */
struct Paso {
    int pausa, t, b, v;
};
std::vector<Paso> guion;
size_t iguion;

void boton(int b, int v) { SDL_SetJoystickVirtualButton(vj, b, v != 0); }

/* una pulsación «humana» en la pausa n: abajo en t, arriba en t + 20 (≈ 100 ms) */
void pulsa(int n, int t, int b) {
    guion.push_back({n, t, b, 1});
    guion.push_back({n, t + 20, b, 0});
}

int nav_log(uint32_t n) {
    if (n) std::fprintf(stderr, "  pausa %d vuelta %d: em_nav(0x%x) abierto=%d\n", pausas, tic, n, em_abierto());
    return em_nav(n);
}

void oy_atajos(uint32_t, int) {}
void oy_pausa(uint32_t fr) {
    if (tic == 0) pausas++; /* la primera vuelta de una pausa (paso() pone tic a 0) */
    ++tic;
    if (em_salir_pedido()) { /* lo de interfaz.cpp (oy_pausa) */
        if (fallos) std::exit(1);
        std::printf("test_menu_mando %s: OK: sale del port desde el menú (pausa %d, vuelta %d, frame %u)\n", modo.c_str(), pausas, tic, fr);
        std::fflush(stdout);
        std::exit(0);
    }
    if (modo == "mantener_menu" && pausas == 1 && tic > 1 && !em_abierto()) menu_cerrado_en_pausa = true;
    while (iguion < guion.size() && guion[iguion].pausa == pausas && guion[iguion].t == tic)
        boton(guion[iguion].b, guion[iguion].v), iguion++;
    if (tic > 3000) {
        FALLO("la pausa %d no acaba (menú %s)", pausas, em_abierto() ? "abierto" : "cerrado");
        std::exit(1);
    }
}

void paso() {
    EntradaFila f;
    (void)entrada_sdl_fila(frame++, motor, &f);
    gc_de_fila(&f, P);
    if (P[0].boton & GC_START) start_al_juego = true;
    tic = 0;
}

/* frames «jugando» a ≈ 60 Hz de reloj (la entrada no lleva ritmo en las pruebas: los 2 s de «salir» son de reloj) */
void jugar(int n) {
    for (int i = 0; i < n; i++) {
        paso();
        SDL_Delay(16);
    }
}

void toque_back() {
    boton(SDL_GAMEPAD_BUTTON_BACK, 1);
    jugar(6);
    boton(SDL_GAMEPAD_BUTTON_BACK, 0);
}

/* Back (y 30 ms después Start) mantenidos jugando durante ms; no se sueltan */
void back_start(int ms) {
    boton(SDL_GAMEPAD_BUTTON_BACK, 1);
    jugar(2);
    boton(SDL_GAMEPAD_BUTTON_START, 1);
    jugar(ms / 16);
}

} // namespace

int main(int argc, char** argv) {
    if (argc < 3) {
        std::fprintf(stderr, "uso: test_menu_mando CARPETA MODO\n");
        return 2;
    }
    const std::string dir = argv[1];
    modo = argv[2];
    mkdir(dir.c_str(), 0777);
    const std::string ini = dir + "/entreno_" + modo + ".ini", mandos = dir + "/mandos.ini";
    std::remove(ini.c_str());
    setenv("SCON4_ENTRENO_INI", ini.c_str(), 1);
    setenv("SCON4_MARCOS_DIR", dir.c_str(), 1);
    for (const char* v : {"SCON4_VENTANA_VISOR", "SCON4_VENTANA_TARJETAS", "SCON4_VENTANA_FORMATO", "SCON4_VENTANA_IDIOMA", "SCON4_VENTANA_TEMA",
                          "SCON4_MANDO_ATAJOS"})
        unsetenv(v);
    if (eo_cargar() != 0) return 1;
    /* el perfil del 8BitDo del usuario (L = LB, R = RB, la cruceta al stick), para el mando virtual 1; atajos de serie */
    FILE* f = std::fopen(mandos.c_str(), "w");
    if (!f) return 1;
    std::fputs("# RKO — mandos.ini de test_menu_mando: el perfil del 8BitDo del usuario en el virtual 1; atajos de serie\n"
               "[perfil \"virtual\"]\ndispositivo = 5343:0001\ntipo = gamepad\nA = sur\nB = oeste\nX = este\nY = norte\nZ = rt\nL = lb\nR = rb\n"
               "START = start\nstick.arriba = cruceta.arriba\nstick.abajo = cruceta.abajo\nstick.izquierda = cruceta.izquierda\n"
               "stick.derecha = cruceta.derecha\nstick = izq\nc = der\n",
               f);
    std::fclose(f);
    EntradaConfig c;
    std::memset(&c, 0, sizeof c);
    c.mandos = mandos.c_str();
    c.ritmo = 0, c.pausa = 1, c.solo_virtuales = 1, c.silencio = 1;
    if (entrada_sdl_iniciar(&c) != 0) return 1;
    static const EntradaSdlVisor oy = {oy_atajos, oy_pausa};
    static const EntradaSdlMenu menu = {em_abierto, nav_log};
    entrada_sdl_registrar_oyente(&oy, 0);
    entrada_sdl_registrar_menu(&menu);
    if (!entrada_sdl_virtual_nuevo(0, &vj)) return 1;
    paso();
    boton(SDL_GAMEPAD_BUTTON_START, 1); /* se une al puerto 1 (ese START no llega al juego) */
    paso();
    boton(SDL_GAMEPAD_BUTTON_START, 0);
    jugar(5);
    start_al_juego = false;
    const int A = SDL_GAMEPAD_BUTTON_SOUTH, B = SDL_GAMEPAD_BUTTON_EAST; /* por posición, como el menú */

    if (modo == "fila") {
        pulsa(1, 20, A), pulsa(1, 60, A);
        toque_back();
        jugar(10);
        FALLO("no sale");
    } else if (modo == "fila_vuelta") {
        pulsa(1, 20, SDL_GAMEPAD_BUTTON_RIGHT_SHOULDER), pulsa(1, 60, SDL_GAMEPAD_BUTTON_DPAD_DOWN), pulsa(1, 100, SDL_GAMEPAD_BUTTON_DPAD_UP);
        pulsa(1, 140, A), pulsa(1, 180, B), pulsa(1, 220, A), pulsa(1, 260, A);
        toque_back();
        jugar(10);
        FALLO("no sale");
    } else if (modo == "fila_no") {
        pulsa(1, 20, A), pulsa(1, 60, B);
        guion.push_back({1, 100, SDL_GAMEPAD_BUTTON_BACK, 1}), guion.push_back({1, 120, SDL_GAMEPAD_BUTTON_BACK, 0});
        toque_back();
        const uint32_t f0 = frame;
        jugar(30);
        if (pausas != 1 || em_abierto() || em_salir_pedido() || frame < f0 + 30) FALLO("pausas %d, menú %d, salir %d", pausas, em_abierto(), em_salir_pedido());
    } else if (modo == "mantener" || modo == "mantener_no") {
        /* en la pausa (la pone el atajo a los 2 s): soltar Back (vuelta 20) y Start (40) y contestar en la 80 */
        guion.push_back({1, 20, SDL_GAMEPAD_BUTTON_BACK, 0}), guion.push_back({1, 40, SDL_GAMEPAD_BUTTON_START, 0});
        pulsa(1, 80, modo == "mantener" ? A : B);
        const uint64_t t0 = SDL_GetTicks();
        back_start(2600); /* la pausa llega a los ≈ 2 s, dentro de este jugar() */
        const uint64_t t1 = SDL_GetTicks();
        if (pausas != 1) FALLO("Back+Start 2,6 s: %d pausas (esperaba 1)", pausas);
        if (modo == "mantener") FALLO("no sale");
        jugar(30);
        if (em_abierto() || em_salir_pedido() || pausas != 1) FALLO("tras «no»: menú %d, salir %d, pausas %d", em_abierto(), em_salir_pedido(), pausas);
        if (start_al_juego) FALLO("START ha llegado al juego");
        std::printf("  (Back+Start mantenidos %llu ms de reloj)\n", static_cast<unsigned long long>(t1 - t0));
    } else if (modo == "corto") {
        back_start(500);
        boton(SDL_GAMEPAD_BUTTON_BACK, 0), boton(SDL_GAMEPAD_BUTTON_START, 0);
        jugar(20);
        back_start(1500);
        boton(SDL_GAMEPAD_BUTTON_START, 0); /* Start antes que Back */
        jugar(3);
        boton(SDL_GAMEPAD_BUTTON_BACK, 0);
        jugar(30);
        if (pausas != 0 || em_abierto()) FALLO("Back+Start corto: %d pausas, menú %d", pausas, em_abierto());
        if (start_al_juego) FALLO("START ha llegado al juego");
    } else if (modo == "mantener_menu") {
        /* abierto con el toque de Back; abajo (una fila de Visor); Back (vuelta 40) y Start (46) hasta la 560 (≈ 2,6 s); A en la 600 */
        pulsa(1, 20, SDL_GAMEPAD_BUTTON_DPAD_DOWN);
        guion.push_back({1, 40, SDL_GAMEPAD_BUTTON_BACK, 1}), guion.push_back({1, 46, SDL_GAMEPAD_BUTTON_START, 1});
        guion.push_back({1, 560, SDL_GAMEPAD_BUTTON_BACK, 0}), guion.push_back({1, 580, SDL_GAMEPAD_BUTTON_START, 0});
        pulsa(1, 600, A);
        toque_back();
        jugar(10);
        FALLO("no sale");
    } else {
        std::fprintf(stderr, "modo desconocido %s\n", modo.c_str());
        return 2;
    }
    if (modo == "mantener_menu" && menu_cerrado_en_pausa) FALLO("el menú se cerró durante Back+Start");
    if (fallos) return 1;
    std::printf("test_menu_mando %s: OK (no sale; %d pausas, frame %u)\n", modo.c_str(), pausas, frame);
    return 0;
}
