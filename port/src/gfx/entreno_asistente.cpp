/* RKO (12/11/26 18:43) — T7.21b (B): el asistente de asignar botones en pantalla: la pestaña «Mandos» del menú de entrenamiento (entreno.h,
 * ea_*; el menú, entreno_menu.cpp, es de A). La máquina de estados es la de `scon4-mando asignar` (port/src/input/asignacion.h): los
 * mismos 16 pasos, la misma espera de reposo, la misma captura, el mismo perfil y la misma escritura en mandos.ini. Aquí: la lista
 * de mandos, el paso a paso dibujado (el mando de GameCube con el botón que toca, lo capturado, el tiempo que queda), el repaso
 * antes de guardar, la escritura en el mandos.ini que usa el port y la recarga en caliente (entrada_sdl_recargar_mandos).
 *
 * Vistas:  LISTA → (A) PREPARADO → (Empezar) CAPTURANDO → (16 pasos) REVISAR → (Guardar) HECHO → LISTA.
 *   LISTA       los mandos conectados (puerto, nombre, VID:PID, perfil); A elige; B no es nuestro (el menú vuelve o cierra).
 *   PREPARADO   qué se va a hacer y dónde se guarda; «Empezar» / «Volver».
 *   CAPTURANDO  el mando elegido es del asistente (entrada_sdl_capturar: sin atajos, sin menú, sin juego). Lo que llega por `nav`
 *               es de otro mando o del teclado: B cancela, izquierda deshace el último paso, derecha o A saltan este. Sin otro
 *               mando, un paso se salta solo a los 8 s (como en la terminal).
 *   REVISAR     los 16 pasos en dos columnas; A en uno lo repite; «Guardar» / «Descartar» (B lleva a «Descartar»; otra B descarta).
 *   HECHO       el resultado (escrito, releído y con qué perfil juega ahora el mando).
 * EL NOMBRE DEL PERFIL (decisión de B): si el mando ya tiene en mandos.ini un perfil cuyo filtro casa con él (VID:PID, serie, guid
 * o nombre), se reescribe ESE perfil (su sección), conservando su filtro y sus ajustes (zona muerta, saturación, gatillo.click,
 * umbral, socd, puerta): si se añadiera otro con el nombre del dispositivo, el de antes (que va primero en el fichero y empata en
 * prioridad) seguiría mandando. Si no (perfil de serie, genérico o ninguno), un perfil nuevo con el nombre del dispositivo, como
 * `scon4-mando asignar` sin --perfil. Nunca escribe [jugador.N] (los puertos no cambian).
 *
 * Variables (SOLO PRUEBAS): SCON4_ASISTENTE_VIRTUAL=1 — con un mando virtual de SDL (SCON4_MANDO_VIRTUAL) elegido, el asistente lo
 * «pulsa» él mismo en cada paso (asig_virtual_actuar: lo de `scon4-mando asignar --virtual`, o SCON4_ASIGNAR_PULSA).
 *
 * RKO (15/11/26 12:25) — T8.3b (A): EL IDIOMA (build/t83b/REGLAS.md): todo lo que se dibuja pasa por tx() (textos.h; catálogo en textos_a.inc), en el
 * idioma vigente y al momento: los avisos de la lista y el resultado de guardar se guardan como ids y datos, y el texto se compone al
 * dibujar. Lo que va a stderr sigue en español (tx(id, Idioma::es): byte a byte lo de antes). Lo que sale de mandos.ini (los nombres
 * de las entradas: «sur», «b3», «h0.arriba»…) se enseña como se escribe en el fichero. */
#include "entreno.h"
#include "sobre.h"
#include "textos.h" /* RKO (15/11/26 12:25) — T8.3b (A): tx() */

#include <imgui.h>

#ifndef SCON4_SDL
/* sin SDL3 no hay fuente «vivo» ni mandos: la pestaña lo dice y no hace nada */
extern "C" int ea_capturando(void) { return 0; }
extern "C" int ea_nav(uint32_t) { return 0; }
extern "C" uint32_t ea_cambios(void) { return 0; }
extern "C" void ea_dibujar(const SobreMarco*) { ImGui::TextWrapped("%s", tx(TextoId::ea_sin_sdl)); }
#else

#include "asignacion.h" /* las dos traen su extern "C" */
#include "entrada_sdl.h"

#include <algorithm>
#include <cmath>
#include <cstdarg>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <initializer_list> /* RKO (15/11/26 12:42) — T8.3b (R): perfil_visible */

namespace {

constexpr uint64_t PASO_MS = 8000; /* como `scon4-mando asignar` (--paso 8) */
constexpr int MAX_MANDOS = 8;
constexpr int FILA_GUARDAR = ASIG_PASOS, FILA_DESCARTAR = ASIG_PASOS + 1;

enum class Vista { Lista, Preparado, Capturando, Revisar, Hecho };

/* colores (los de la interfaz: interfaz.cpp) */
constexpr ImU32 COL_TEXTO = IM_COL32(240, 240, 240, 255);
constexpr ImU32 COL_TENUE = IM_COL32(170, 174, 184, 255);
constexpr ImU32 COL_VERDE = IM_COL32(96, 214, 120, 255);
constexpr ImU32 COL_AMBAR = IM_COL32(245, 196, 66, 255);
constexpr ImU32 COL_ROJO = IM_COL32(240, 96, 80, 255);
constexpr ImU32 COL_CUERPO = IM_COL32(70, 66, 110, 255);  /* el mando: índigo de GameCube */
constexpr ImU32 COL_BORDE = IM_COL32(150, 146, 200, 255);

struct Ea {
    Vista v = Vista::Lista;
    int sel = 0;                       /* fila elegida en LISTA / PREPARADO */
    int fila = FILA_GUARDAR;           /* fila elegida en REVISAR */
    EntradaSdlDisp ds[MAX_MANDOS] = {};
    int nds = 0;
    EntradaSdlDisp m{};                /* el mando elegido */
    Perfil base{};
    bool hay_base = false;             /* reescribe el perfil que ya tenía (su filtro casa con el mando) */
    char nombre[64] = "";
    char ruta[1024] = "";
    Asignacion a{};
    int ev = ASIG_EV_NADA;             /* lo último que pasó (para el destello) */
    int ev_paso = -1;
    uint64_t t_ev = 0;
    bool ok = false;                   /* HECHO: bien o mal */
    /* RKO (15/11/26 12:25) — T8.3b (A): el resultado (HECHO) y el aviso de la lista, como ids y datos: el texto se compone al dibujar, en el idioma
     * vigente (msg_componer). Antes, char msg[2400] y char aviso[256] ya escritos en español */
    int msg_tipo = 0;                  /* MSG_* */
    int msg_rc = 0;                    /* MSG_NO_GUARDADO: el código de asig_guardar / asig_comprobar */
    int msg_puerto = 0;                /* MSG_OK: el puerto que tiene ahora (0 = ninguno) */
    char msg_perfil[64] = "";          /* MSG_OTRO: el perfil que le toca ("" = ninguno) */
    TextoId aviso = TextoId::N_TEXTOS; /* N_TEXTOS = sin aviso */
    int actor = -1;                    /* SCON4_ASISTENTE_VIRTUAL: −1 sin leer */
    int clave = -1;                    /* vista, paso y fase de la última mirada (ea_cambios) */
    uint32_t cambios = 0;
};
Ea g;

uint64_t ahora() { return SDL_GetTicks(); }

bool actor_activo() {
    if (g.actor < 0) {
        const char* v = std::getenv("SCON4_ASISTENTE_VIRTUAL");
        g.actor = v != nullptr && v[0] == '1' ? 1 : 0;
    }
    return g.actor == 1;
}

/* el mando virtual de SDL del elegido (pruebas), o nullptr */
SDL_Joystick* virtual_elegido() {
    if (!actor_activo() || !g.m.virtual_ || g.m.ident.vid != 0x5343 || g.m.ident.pid < 1 || g.m.ident.pid > 4) return nullptr;
    return entrada_sdl_virtual_js(g.m.ident.pid - 1);
}

void refrescar_lista() {
    g.nds = entrada_sdl_dispositivos(g.ds, MAX_MANDOS);
    if (g.sel >= g.nds) g.sel = std::max(0, g.nds - 1);
}

/* nombre legible de un destino del paso k («stick arriba», «C izquierda»…). RKO (15/11/26 12:25) — T8.3b (A): en el idioma `i` (la pantalla, el
 * vigente; stderr, siempre es). Los botones (A … START) se llaman igual en las dos */
const char* nombre_paso(int k, Idioma i = tx_idioma()) {
    static const char* const botones[8] = {"A", "B", "X", "Y", "Z", "L", "R", "START"};
    static const TextoId dirs[8] = {TextoId::ea_paso_stick_arriba, TextoId::ea_paso_stick_abajo, TextoId::ea_paso_stick_izquierda,
                                    TextoId::ea_paso_stick_derecha, TextoId::ea_paso_c_arriba,   TextoId::ea_paso_c_abajo,
                                    TextoId::ea_paso_c_izquierda,   TextoId::ea_paso_c_derecha};
    static_assert(ASIG_PASOS == 16, "8 botones y 8 direcciones");
    if (k < 0 || k >= ASIG_PASOS) return "";
    return k < 8 ? botones[k] : tx(dirs[k - 8], i);
}

/* RKO (15/11/26 12:25) — T8.3b (A): la entrada capturada, para la pantalla: lo que escribe mandos_entrada_txt es el vocabulario de mandos.ini, en
 * español («sur», «izq.arriba», «h0.derecha», «tecla:…»); en inglés, con sus palabras por tx() («south», «L-stick up», «h0.right», «key:…»; en
 * español, tx da el mismo texto que el fichero). Lo que no son palabras (b3, a2+, lt, rb, start…) queda igual. El fichero y stderr siguen con el
 * vocabulario de mandos.ini. Los literales de aquí son ese vocabulario (claves del fichero), no texto de la interfaz. */
void entrada_pantalla(char* b, size_t n, Idioma i) {
    struct Par { const char* clave; TextoId id; };
    static const Par BOTON[] = {{"sur", TextoId::ea_ent_sur},   {"este", TextoId::ea_ent_este}, {"oeste", TextoId::ea_ent_oeste},
                                {"norte", TextoId::ea_ent_norte}, {"izq", TextoId::ea_ent_izq},   {"der", TextoId::ea_ent_der}};
    static const Par DIR[] = {{"arriba", TextoId::ea_ent_arriba}, {"abajo", TextoId::ea_ent_abajo}, {"izquierda", TextoId::ea_ent_izquierda},
                              {"derecha", TextoId::ea_ent_derecha}};
    char t[64];
    std::snprintf(t, sizeof t, "%s", b);
    for (const Par& p : BOTON)
        if (std::strcmp(t, p.clave) == 0) return (void)std::snprintf(b, n, "%s", tx(p.id, i));
    if (std::strncmp(t, "tecla:", 6) == 0) return (void)std::snprintf(b, n, tx(TextoId::ea_ent_tecla, i), t + 6);
    const char* punto = std::strchr(t, '.');
    if (punto == nullptr) return;
    const char* dir = nullptr;
    for (const Par& p : DIR)
        if (std::strcmp(punto + 1, p.clave) == 0) dir = tx(p.id, i);
    if (dir == nullptr) return;
    if (std::strncmp(t, "izq.", 4) == 0) std::snprintf(b, n, tx(TextoId::ea_ent_izq_dir, i), dir);
    else if (std::strncmp(t, "der.", 4) == 0) std::snprintf(b, n, tx(TextoId::ea_ent_der_dir, i), dir);
    else std::snprintf(b, n, "%.*s.%s", static_cast<int>(punto - t), t, dir); /* h0.arriba → h0.up */
}

const char* texto_entrada(int k, char* b, size_t n, Idioma i = tx_idioma()) {
    if (!g.a.tiene[k]) return std::snprintf(b, n, "%s", tx(TextoId::ea_sin_asignar, i)), b;
    mandos_entrada_txt(&g.a.cap[k], b, n);
    entrada_pantalla(b, n, i); /* T8.3b (A); en español, el mismo texto */
    return b;
}

void a_lista(TextoId aviso) {
    if (aviso != TextoId::N_TEXTOS && g.v == Vista::Revisar) std::fprintf(stderr, "scon4: asistente: descartado (no se guarda nada)\n");
    entrada_sdl_capturar(0);
    asig_virtual_actuar(virtual_elegido(), -1, 0);
    g.v = Vista::Lista;
    g.aviso = aviso; /* T8.3b (A): el id; el texto, al dibujar */
    refrescar_lista();
}
void a_lista() { a_lista(TextoId::N_TEXTOS); }

/* LISTA → PREPARADO con el mando i */
void elegir(int i) {
    if (i < 0 || i >= g.nds) return;
    g.m = g.ds[i];
    g.aviso = TextoId::N_TEXTOS;
    const Mandos* ms = entrada_sdl_mandos();
    std::snprintf(g.ruta, sizeof g.ruta, "%s", ms != nullptr ? ms->ruta : "");
    EstadoDisp e;
    g.hay_base = g.m.perfil_fichero && entrada_sdl_estado_de(g.m.id, &e, &g.base) && mandos_filtro_casa(&g.base.filtro, &g.m.ident);
    std::snprintf(g.nombre, sizeof g.nombre, "%.63s", g.hay_base ? g.base.nombre : g.m.ident.nombre);
    g.v = Vista::Preparado;
    g.sel = 0;
}

void empezar() {
    asig_empezar(&g.a, g.m.gamepad, PASO_MS, ahora());
    entrada_sdl_capturar(g.m.id);
    g.ev = ASIG_EV_NADA, g.ev_paso = -1;
    g.v = Vista::Capturando;
    std::fprintf(stderr, "scon4: asistente: asignando «%s» %04x:%04x (%s) para el perfil «%s» de %s\n", g.m.ident.nombre, g.m.ident.vid,
                 g.m.ident.pid, g.m.gamepad ? "gamepad" : "en crudo", g.nombre, g.ruta);
}

/* la máquina de estados, con el reloj: en cada vuelta de la pausa (ea_nav) y al dibujar */
void avanzar() {
    if (g.v != Vista::Capturando) return;
    EstadoDisp s;
    if (!entrada_sdl_estado_de(g.m.id, &s, nullptr)) {
        a_lista(TextoId::ea_aviso_desconectado);
        std::fprintf(stderr, "scon4: asistente: «%s» desconectado durante la asignación: cancelada\n", g.m.ident.nombre);
        return;
    }
    const uint64_t t = ahora();
    if (SDL_Joystick* vj = virtual_elegido()) /* pruebas: como `scon4-mando asignar --virtual` */
        asig_virtual_actuar(vj, g.a.paso, g.a.fase == ASIG_ARMADO && t - g.a.t_armado >= ASIG_ACTOR_MS);
    const int k = g.a.paso;
    const int ev = asig_avanzar(&g.a, &s, t);
    if (ev == ASIG_EV_CAPTURADA || ev == ASIG_EV_SALTADO) {
        char b[48];
        g.ev = ev, g.ev_paso = k, g.t_ev = t;
        std::fprintf(stderr, "scon4: asistente:   %-16s -> %s\n", nombre_paso(k, Idioma::es), texto_entrada(k, b, sizeof b, Idioma::es));
    }
    if (g.a.fase == ASIG_FIN) {
        asig_virtual_actuar(virtual_elegido(), -1, 0);
        entrada_sdl_capturar(0); /* lo que siga pulsado, tragado hasta soltarlo todo */
        g.v = Vista::Revisar;
        g.fila = FILA_GUARDAR;
    }
}

/* RKO (15/11/26 12:25) — T8.3b (A): el resultado de guardar (HECHO), compuesto en el idioma `i`: la pantalla (el vigente, al dibujar) y stderr (es,
 * byte a byte el texto de antes) */
enum { MSG_NO_GUARDADO, MSG_NO_RELEIDO, MSG_OK, MSG_OTRO };

/* RKO (15/11/26 12:42) — T8.3b (R): los perfiles de serie de mandos.c se llaman en español («gamepad (de serie)», «teclado (de serie)»): en la
 * pantalla, en el idioma `i` (como las tarjetas: interfaz.cpp, nombre_visible); los de mandos.ini, tal cual. En español, el mismo texto */
const char* perfil_visible(const char* n, Idioma i) {
    for (TextoId id : {TextoId::iz_gamepad_serie, TextoId::iz_teclado_serie})
        if (std::strcmp(n, tx(id, Idioma::es)) == 0) return tx(id, i);
    return n;
}

void msg_componer(Idioma i, char* out, size_t n) {
    switch (g.msg_tipo) {
    case MSG_NO_GUARDADO: {
        static const TextoId por[] = {TextoId::N_TEXTOS, TextoId::ea_por_escribir, TextoId::N_TEXTOS, TextoId::ea_por_errores,
                                      TextoId::ea_por_sin_perfil, TextoId::ea_por_distinto};
        const char* p = g.msg_rc >= 1 && g.msg_rc <= 5 ? tx(por[g.msg_rc], i) : "?"; /* el 2 no lo da asig_guardar: "" como antes */
        std::snprintf(out, n, tx(TextoId::ea_msg_no_guardado, i), p, g.ruta);
        return;
    }
    case MSG_NO_RELEIDO: std::snprintf(out, n, tx(TextoId::ea_msg_no_releido, i), g.ruta); return;
    case MSG_OK: {
        char donde[48];
        if (g.msg_puerto) std::snprintf(donde, sizeof donde, tx(TextoId::ea_donde_puerto, i), g.msg_puerto);
        else std::snprintf(donde, sizeof donde, "%s", tx(TextoId::ea_donde_sin, i));
        std::snprintf(out, n, tx(TextoId::ea_msg_ok, i), g.nombre, g.ruta, g.m.ident.nombre, donde);
        return;
    }
    case MSG_OTRO:
        std::snprintf(out, n, tx(TextoId::ea_msg_otro, i), g.nombre, g.ruta, g.m.ident.nombre,
                      g.msg_perfil[0] ? perfil_visible(g.msg_perfil, i) : tx(TextoId::ea_ninguno, i)); /* T8.3b (R): perfil_visible */
        return;
    }
    if (n) out[0] = 0;
}

void guardar() {
    Perfil p;
    char cuerpo[4096];
    char msg[2400]; /* lo que va a stderr, en español */
    int otro = 0;
    asig_perfil(&g.a, g.nombre, &g.m.ident, g.hay_base ? &g.base : nullptr, &p);
    mandos_perfil_txt(&p, cuerpo, sizeof cuerpo);
    int rc = asig_guardar(g.ruta, g.nombre, cuerpo, 0, &g.m.ident);
    if (rc == 0) rc = asig_comprobar(g.ruta, g.nombre, cuerpo, &g.m.ident, g.m.puerto, &otro);
    g.v = Vista::Hecho;
    g.ok = rc == 0;
    if (rc != 0) {
        g.msg_tipo = MSG_NO_GUARDADO, g.msg_rc = rc;
        msg_componer(Idioma::es, msg, sizeof msg);
        std::fprintf(stderr, "scon4: asistente: %s\n", msg);
        return;
    }
    std::fprintf(stderr, "scon4: asistente: perfil «%s» escrito en %s (solo esa sección) y comprobado\n", g.nombre, g.ruta);
    if (entrada_sdl_recargar_mandos() != 0) {
        g.ok = false;
        g.msg_tipo = MSG_NO_RELEIDO;
        return;
    }
    refrescar_lista();
    const EntradaSdlDisp* d = nullptr;
    for (int i = 0; i < g.nds; i++)
        if (g.ds[i].id == g.m.id) d = &g.ds[i];
    g.msg_puerto = d != nullptr && d->puerto ? d->puerto : 0;
    if (d != nullptr && std::strcmp(d->perfil, g.nombre) == 0) {
        g.msg_tipo = MSG_OK;
    } else {
        g.ok = otro == 0;
        g.msg_tipo = MSG_OTRO;
        std::snprintf(g.msg_perfil, sizeof g.msg_perfil, "%s", d != nullptr && d->perfil[0] ? d->perfil : "");
    }
    msg_componer(Idioma::es, msg, sizeof msg);
    std::fprintf(stderr, "scon4: asistente: %s\n", msg);
}

/* ------------------------------------------------------------------ el mando de GameCube dibujado ---- */
/* En una caja de 100 × 64 unidades: cuerpo y asas, L/R/Z arriba, stick a la izquierda, cruceta abajo a la izquierda, START en el
 * centro, A grande con B, X e Y alrededor, y el stick C abajo a la derecha. `paso` = el que toca (resaltado, −1 ninguno). */
struct Pieza {
    float x, y, r;   /* círculo; r < 0: rectángulo de semiancho −r y semialto 3 (L, R, Z) */
    ImU32 col;
    const char* txt;
};
constexpr Pieza PIEZAS[8] = {
    {77, 30, 7.5f, IM_COL32(64, 190, 120, 255), "A"},  {67, 38, 4.5f, IM_COL32(220, 70, 70, 255), "B"},
    {87, 25, 4.5f, IM_COL32(205, 205, 215, 255), "X"}, {75, 18.5f, 4.5f, IM_COL32(205, 205, 215, 255), "Y"},
    {80, 10.5f, -7, IM_COL32(140, 90, 220, 255), "Z"}, {20, 4, -11, IM_COL32(170, 170, 180, 255), "L"},
    {80, 4, -11, IM_COL32(170, 170, 180, 255), "R"},   {50, 31, 3.2f, IM_COL32(170, 170, 180, 255), "START"},
};
constexpr float STICK_X = 24, STICK_Y = 29, STICK_R = 8.5f, C_X = 59, C_Y = 52, C_R = 6.f, CRU_X = 36, CRU_Y = 49;

void flecha(ImDrawList* dl, ImVec2 c, float r, float largo, int dir, float s, ImU32 col) {
    static const float dx[4] = {0, 0, -1, 1}, dy[4] = {-1, 1, 0, 0};
    const ImVec2 p(c.x + dx[dir] * (r + 2.f) * s, c.y + dy[dir] * (r + 2.f) * s);
    const ImVec2 q(c.x + dx[dir] * (r + largo) * s, c.y + dy[dir] * (r + largo) * s);
    const float w = 3.2f * s;
    dl->AddLine(p, q, col, std::max(1.f, 1.6f * s)); /* desde el borde: el rótulo del stick se sigue leyendo */
    const ImVec2 o(-dy[dir] * w, dx[dir] * w);
    dl->AddTriangleFilled(ImVec2(q.x + dx[dir] * w * 1.4f, q.y + dy[dir] * w * 1.4f), ImVec2(q.x + o.x, q.y + o.y),
                          ImVec2(q.x - o.x, q.y - o.y), col);
}

void dibujar_mando(ImDrawList* dl, ImVec2 o, float s, int paso, float pulso) {
    auto P = [&](float x, float y) { return ImVec2(o.x + x * s, o.y + y * s); };
    ImFont* f = ImGui::GetFont();
    const float tx = std::max(7.f, 5.f * s);
    auto rotulo = [&](ImVec2 c, const char* t, float px, ImU32 col) {
        const ImVec2 m = f->CalcTextSizeA(px, 1e9f, 0.f, t);
        dl->AddText(f, px, ImVec2(std::floor(c.x - m.x * 0.5f), std::floor(c.y - m.y * 0.5f)), col, t);
    };
    const ImU32 resalte = IM_COL32(255, 214, 80, static_cast<int>(150 + 105 * pulso));
    const float grueso = std::max(2.f, 1.4f * s);
    /* cuerpo y asas */
    dl->AddCircleFilled(P(22, 47), 15 * s, COL_CUERPO);
    dl->AddCircleFilled(P(78, 47), 15 * s, COL_CUERPO);
    dl->AddRectFilled(P(26, 38), P(74, 59), COL_CUERPO, 8 * s); /* la parte de abajo, entre las asas (cruceta y C) */
    dl->AddRectFilled(P(8, 9), P(92, 46), COL_CUERPO, 14 * s);
    dl->AddRect(P(8, 9), P(92, 46), COL_BORDE, 14 * s, 0, std::max(1.f, 0.5f * s));
    /* L, R, Z, A, B, X, Y, START */
    for (int k = 0; k < 8; k++) {
        const Pieza& q = PIEZAS[k];
        const bool hecho = g.a.tiene[k], toca = paso == k;
        const ImU32 col = hecho || toca ? q.col : (q.col & ~IM_COL32_A_MASK) | IM_COL32(0, 0, 0, 110);
        if (q.r > 0) {
            dl->AddCircleFilled(P(q.x, q.y), q.r * s, col);
            if (toca) dl->AddCircle(P(q.x, q.y), (q.r + 1.8f) * s, resalte, 0, grueso);
            if (k == 7) rotulo(P(q.x, q.y + q.r + 3.5f), q.txt, tx * 0.8f, COL_TENUE);
            else rotulo(P(q.x, q.y), q.txt, tx * (k == 0 ? 1.3f : 1.f), IM_COL32(20, 20, 30, 255));
        } else {
            dl->AddRectFilled(P(q.x + q.r, q.y - 3), P(q.x - q.r, q.y + 3), col, 2.5f * s);
            if (toca) dl->AddRect(P(q.x + q.r - 1.5f, q.y - 4.5f), P(q.x - q.r + 1.5f, q.y + 4.5f), resalte, 3 * s, 0, grueso);
            rotulo(P(q.x, q.y), q.txt, tx, IM_COL32(20, 20, 30, 255));
        }
    }
    /* cruceta (no se asigna: la mueve el perfil como el stick) */
    dl->AddRectFilled(P(CRU_X - 6, CRU_Y - 2), P(CRU_X + 6, CRU_Y + 2), IM_COL32(40, 40, 50, 255), 1 * s);
    dl->AddRectFilled(P(CRU_X - 2, CRU_Y - 6), P(CRU_X + 2, CRU_Y + 6), IM_COL32(40, 40, 50, 255), 1 * s);
    /* stick y stick C, con la flecha de la dirección que toca */
    for (int c = 0; c < 2; c++) {
        const int base = c ? 12 : 8;
        int hechos = 0;
        for (int d = 0; d < 4; d++) hechos += g.a.tiene[base + d];
        const ImVec2 ce = c ? P(C_X, C_Y) : P(STICK_X, STICK_Y);
        const float r = c ? C_R : STICK_R;
        const ImU32 col = c ? IM_COL32(240, 200, 60, 255) : IM_COL32(200, 200, 210, 255);
        dl->AddCircleFilled(ce, (r + 2.5f) * s, IM_COL32(40, 40, 50, 255));
        dl->AddCircleFilled(ce, r * s, hechos || (paso >= base && paso < base + 4) ? col : (col & ~IM_COL32_A_MASK) | IM_COL32(0, 0, 0, 110));
        rotulo(ce, c ? "C" : ::tx(TextoId::ea_rotulo_stick), tx * (c ? 1.f : 0.8f), IM_COL32(20, 20, 30, 255));
        if (paso >= base && paso < base + 4) {
            dl->AddCircle(ce, (r + 3.5f) * s, resalte, 0, grueso);
            flecha(dl, ce, r, c ? 5.f : 8.f, paso - base, s, resalte); /* la del C, corta: no pisa la B */
        }
    }
}

/* ------------------------------------------------------------------ las vistas ---- */
/* texto con color: partido en líneas (texto_col) o en una sola (celda, para las tablas) */
void texto_col(ImU32 col, const char* fmt, ...) IM_FMTARGS(2);
void texto_col(ImU32 col, const char* fmt, ...) {
    va_list ap;
    va_start(ap, fmt);
    ImGui::PushStyleColor(ImGuiCol_Text, col);
    ImGui::TextWrappedV(fmt, ap);
    ImGui::PopStyleColor();
    va_end(ap);
}
void celda(ImU32 col, const char* fmt, ...) IM_FMTARGS(2);
void celda(ImU32 col, const char* fmt, ...) {
    va_list ap;
    va_start(ap, fmt);
    ImGui::PushStyleColor(ImGuiCol_Text, col);
    ImGui::TextV(fmt, ap);
    ImGui::PopStyleColor();
    va_end(ap);
}

void vista_lista() {
    refrescar_lista();
    ImGui::TextUnformatted(tx(TextoId::ea_lista_titulo));
    texto_col(COL_TENUE, tx(TextoId::ea_lista_fichero), entrada_sdl_mandos() != nullptr ? entrada_sdl_mandos()->ruta : "?");
    if (g.aviso != TextoId::N_TEXTOS) texto_col(COL_AMBAR, "%s", tx(g.aviso));
    ImGui::Separator();
    if (g.nds == 0) {
        texto_col(COL_TENUE, "%s", tx(TextoId::ea_lista_vacia));
        return;
    }
    if (ImGui::BeginTable("mandos", 4, ImGuiTableFlags_RowBg | ImGuiTableFlags_PadOuterX)) {
        const float f = ImGui::GetFontSize();
        ImGui::TableSetupColumn(tx(TextoId::ea_col_puerto), ImGuiTableColumnFlags_WidthFixed, 3.5f * f);
        ImGui::TableSetupColumn(tx(TextoId::ea_col_mando), ImGuiTableColumnFlags_WidthStretch, 1.f);
        ImGui::TableSetupColumn("VID:PID", ImGuiTableColumnFlags_WidthFixed, 5.5f * f);
        ImGui::TableSetupColumn(tx(TextoId::ea_col_perfil), ImGuiTableColumnFlags_WidthStretch, 0.8f);
        ImGui::TableHeadersRow();
        for (int i = 0; i < g.nds; i++) {
            const EntradaSdlDisp& d = g.ds[i];
            char p[16], v[16];
            ImGui::TableNextRow();
            ImGui::TableNextColumn();
            if (d.puerto) std::snprintf(p, sizeof p, "P%d##%d", d.puerto, i);
            else std::snprintf(p, sizeof p, "-##%d", i);
            if (ImGui::Selectable(p, g.sel == i, ImGuiSelectableFlags_SpanAllColumns)) g.sel = i, elegir(i);
            ImGui::TableNextColumn();
            ImGui::TextUnformatted(d.ident.nombre);
            ImGui::TableNextColumn();
            std::snprintf(v, sizeof v, "%04x:%04x", d.ident.vid, d.ident.pid);
            ImGui::TextUnformatted(v);
            ImGui::TableNextColumn();
            if (d.perfil[0]) /* T8.3b (R): perfil_visible (antes, «gamepad (de serie)» salía en español también en inglés) */
                celda(d.perfil_fichero ? COL_TEXTO : COL_TENUE, "%s%s", perfil_visible(d.perfil, tx_idioma()), d.perfil_fichero ? "" : tx(TextoId::ea_de_serie));
            else celda(COL_AMBAR, "%s", tx(TextoId::ea_ninguno));
        }
        ImGui::EndTable();
    }
    ImGui::Spacing();
    texto_col(COL_TENUE, "%s", tx(TextoId::ea_lista_pie));
}

bool opcion(const char* txt, bool elegida) { return ImGui::Selectable(txt, elegida, 0, ImVec2(ImGui::CalcTextSize(txt).x + 8.f, 0.f)); }

void vista_preparado() {
    ImGui::Text(tx(TextoId::ea_prep_mando), g.m.ident.nombre, g.m.ident.vid, g.m.ident.pid);
    texto_col(COL_TENUE, "%s · %s", g.m.puerto ? (g.m.puerto == 1 ? "P1" : g.m.puerto == 2 ? "P2" : g.m.puerto == 3 ? "P3" : "P4") : tx(TextoId::ea_prep_sin_puerto),
              tx(g.m.gamepad ? TextoId::ea_prep_gamepad : TextoId::ea_prep_crudo));
    ImGui::Spacing();
    if (g.hay_base)
        ImGui::TextWrapped(tx(TextoId::ea_prep_reescribe), g.nombre, g.ruta);
    else
        ImGui::TextWrapped(tx(TextoId::ea_prep_nuevo), g.nombre, g.ruta);
    ImGui::Spacing();
    ImGui::TextWrapped(tx(TextoId::ea_prep_pasos), static_cast<int>(PASO_MS / 1000));
    texto_col(COL_AMBAR, "%s", tx(TextoId::ea_prep_aviso));
    ImGui::Spacing();
    if (opcion(tx(TextoId::ea_empezar), g.sel == 0)) empezar();
    ImGui::SameLine(0.f, 2.f * ImGui::GetFontSize());
    if (opcion(tx(TextoId::ea_volver), g.sel == 1)) a_lista();
}

void vista_capturando() {
    const uint64_t t = ahora();
    const float f = ImGui::GetFontSize();
    /* el dibujo, lo que quepa: como mucho la mitad del ancho y el alto que dejan las 8 filas de lo capturado (y un margen) */
    const ImVec2 hueco = ImGui::GetContentRegionAvail();
    const float fila_h = ImGui::GetTextLineHeight() + 1.f;
    const float alto_dibujo = hueco.y - 8.f * fila_h - 1.5f * f;
    const float s = std::max(0.8f, std::min({hueco.x * 0.45f / 100.f, 22.f * f / 100.f, alto_dibujo / 72.f}));
    const float ancho = 100.f * s;
    const float pulso = 0.5f + 0.5f * std::sin(static_cast<float>(t % 1000) * 6.2831853f / 1000.f);
    const ImVec2 o = ImGui::GetCursorScreenPos();
    dibujar_mando(ImGui::GetWindowDrawList(), o, s, g.a.fase == ASIG_FIN ? -1 : g.a.paso, pulso);
    ImGui::Dummy(ImVec2(ancho, 72.f * s)); /* 64 del mando y lo que asoma la flecha del stick C hacia abajo */
    ImGui::SameLine(0.f, f);
    ImGui::BeginGroup();
    texto_col(COL_TENUE, "%s", g.m.ident.nombre);
    ImGui::Text(tx(TextoId::ea_capt_paso), std::min(g.a.paso + 1, ASIG_PASOS), ASIG_PASOS);
    {   /* el rótulo grande (a 1,8 veces la letra del menú, sin tocar la escala de su ventana) */
        char b[48];
        if (g.a.fase == ASIG_REPOSO) std::snprintf(b, sizeof b, "%s", tx(TextoId::ea_capt_suelta));
        else std::snprintf(b, sizeof b, tx(TextoId::ea_capt_pulsa), nombre_paso(g.a.paso));
        const float px = 1.8f * f;
        const ImVec2 p = ImGui::GetCursorScreenPos();
        ImGui::GetWindowDrawList()->AddText(ImGui::GetFont(), px, p, g.a.fase == ASIG_REPOSO ? COL_TENUE : COL_AMBAR, b);
        ImGui::Dummy(ImVec2(ImGui::GetFont()->CalcTextSizeA(px, 1e9f, 0.f, b).x, px));
    }
    if (g.a.fase == ASIG_ARMADO) {
        const uint64_t r = asig_restante_ms(&g.a, t);
        char b[48];
        std::snprintf(b, sizeof b, tx(TextoId::ea_capt_se_salta), std::ceil(static_cast<double>(r) / 1000.0));
        ImGui::ProgressBar(static_cast<float>(r) / static_cast<float>(PASO_MS), ImVec2(ancho * 0.9f, 0.f), b);
    } else {
        ImGui::Dummy(ImVec2(ancho * 0.9f, ImGui::GetFrameHeight()));
    }
    if (g.ev_paso >= 0 && t - g.t_ev < 1500) {
        char b[48];
        const int rep = asig_repetida(&g.a, g.ev_paso);
        if (g.ev == ASIG_EV_CAPTURADA) texto_col(COL_VERDE, "%s: %s", nombre_paso(g.ev_paso), texto_entrada(g.ev_paso, b, sizeof b));
        else texto_col(COL_TENUE, tx(TextoId::ea_capt_sin_asignar), nombre_paso(g.ev_paso));
        if (rep >= 0) texto_col(COL_AMBAR, tx(TextoId::ea_capt_repetida), nombre_paso(rep));
    }
    ImGui::Spacing();
    texto_col(COL_TENUE, "%s", tx(TextoId::ea_capt_pie));
    ImGui::EndGroup();
    /* lo capturado hasta ahora, en dos columnas (filas apretadas: tiene que caber sin barra de desplazamiento) */
    ImGui::PushStyleVar(ImGuiStyleVar_ItemSpacing, ImVec2(ImGui::GetStyle().ItemSpacing.x, 1.f));
    ImGui::PushStyleVar(ImGuiStyleVar_CellPadding, ImVec2(ImGui::GetStyle().CellPadding.x, 0.f));
    if (ImGui::BeginTable("hecho", 4, ImGuiTableFlags_SizingStretchSame)) {
        for (int r = 0; r < ASIG_PASOS / 2; r++) {
            ImGui::TableNextRow();
            for (int c = 0; c < 2; c++) {
                const int k = r + c * ASIG_PASOS / 2;
                char b[48];
                ImGui::TableNextColumn();
                celda(k == g.a.paso ? COL_AMBAR : COL_TENUE, "%s", nombre_paso(k));
                ImGui::TableNextColumn();
                if (k < g.a.paso || g.a.tiene[k]) celda(g.a.tiene[k] ? (asig_repetida(&g.a, k) >= 0 ? COL_AMBAR : COL_TEXTO) : COL_TENUE,
                                                            "%s", texto_entrada(k, b, sizeof b));
            }
        }
        ImGui::EndTable();
    }
    ImGui::PopStyleVar(2);
}

void vista_revisar() {
    ImGui::TextUnformatted(tx(TextoId::ea_rev_titulo));
    texto_col(COL_TENUE, "%s", tx(TextoId::ea_rev_pie));
    if (ImGui::BeginTable("revisar", 4, ImGuiTableFlags_SizingStretchSame | ImGuiTableFlags_RowBg)) {
        for (int r = 0; r < ASIG_PASOS / 2; r++) {
            ImGui::TableNextRow();
            for (int c = 0; c < 2; c++) {
                const int k = r + c * ASIG_PASOS / 2;
                char b[48], id[40];
                ImGui::TableNextColumn();
                std::snprintf(id, sizeof id, "%s##p%d", nombre_paso(k), k);
                if (ImGui::Selectable(id, g.fila == k)) {
                    g.fila = k;
                    asig_repetir(&g.a, k, ahora());
                    entrada_sdl_capturar(g.m.id);
                    g.v = Vista::Capturando;
                }
                ImGui::TableNextColumn();
                const int rep = asig_repetida(&g.a, k);
                if (!g.a.tiene[k]) celda(COL_TENUE, "%s", tx(TextoId::ea_sin_asignar));
                else if (rep >= 0) celda(COL_AMBAR, "%s (= %s)", texto_entrada(k, b, sizeof b), nombre_paso(rep));
                else celda(COL_TEXTO, "%s", texto_entrada(k, b, sizeof b));
            }
        }
        ImGui::EndTable();
    }
    {   /* lo que hará el perfil con los sticks (como en la terminal) */
        Perfil p;
        asig_perfil(&g.a, g.nombre, &g.m.ident, g.hay_base ? &g.base : nullptr, &p);
        if (p.nasig[D_STICK]) texto_col(COL_TENUE, "%s", tx(TextoId::ea_rev_stick));
        if (p.nasig[D_C]) texto_col(COL_TENUE, "%s", tx(TextoId::ea_rev_c));
    }
    ImGui::Spacing();
    if (opcion(tx(TextoId::ea_rev_guardar), g.fila == FILA_GUARDAR)) guardar();
    ImGui::SameLine(0.f, 2.f * ImGui::GetFontSize());
    if (opcion(tx(TextoId::ea_rev_descartar), g.fila == FILA_DESCARTAR)) a_lista(TextoId::ea_aviso_descartado);
}

void vista_hecho() {
    texto_col(g.ok ? COL_VERDE : COL_ROJO, "%s", tx(g.ok ? TextoId::ea_hecho_bien : TextoId::ea_hecho_mal));
    char msg[2400]; /* T8.3b (A): en el idioma vigente, al dibujar */
    msg_componer(tx_idioma(), msg, sizeof msg);
    ImGui::TextWrapped("%s", msg);
    ImGui::Spacing();
    texto_col(COL_TENUE, "%s", tx(TextoId::ea_hecho_pie));
}

} // namespace

/* lo que se enseña ha cambiado: vista, paso o fase */
static void mirar_cambios() {
    const int k = static_cast<int>(g.v) * 1000 + g.a.paso * 10 + g.a.fase;
    if (k != g.clave) g.clave = k, g.cambios++;
}

/* ------------------------------------------------------------------ API (entreno.h) ---- */
extern "C" int ea_capturando(void) { return g.v == Vista::Capturando ? 1 : 0; }

extern "C" uint32_t ea_cambios(void) {
    mirar_cambios();
    return g.cambios;
}

extern "C" int ea_nav(uint32_t nav) {
    avanzar();
    const uint64_t t = ahora();
    switch (g.v) {
    case Vista::Lista:
        refrescar_lista();
        if (g.nds == 0) return 0;
        if (nav & EM_ARRIBA) return g.sel = (g.sel + g.nds - 1) % g.nds, 1;
        if (nav & EM_ABAJO) return g.sel = (g.sel + 1) % g.nds, 1;
        if (nav & EM_ACEPTAR) return elegir(g.sel), 1;
        return 0;
    case Vista::Preparado:
        if (nav & (EM_IZQ | EM_DER | EM_ARRIBA | EM_ABAJO)) return g.sel ^= 1, 1;
        if (nav & EM_ACEPTAR) return g.sel == 0 ? empezar() : a_lista(), 1;
        if (nav & EM_VOLVER) return a_lista(), 1;
        return 0;
    case Vista::Capturando: /* todo es del asistente; lo que llega es de otro mando o del teclado */
        if (nav & EM_VOLVER) {
            std::fprintf(stderr, "scon4: asistente: cancelado (no se guarda nada)\n");
            a_lista(TextoId::ea_aviso_cancelado);
        } else if (nav & EM_IZQ) {
            if (asig_deshacer(&g.a, t)) std::fprintf(stderr, "scon4: asistente:   (deshecho: otra vez %s)\n", nombre_paso(g.a.paso, Idioma::es));
        } else if (nav & (EM_DER | EM_ACEPTAR)) {
            const int k = g.a.paso;
            std::fprintf(stderr, "scon4: asistente:   %-16s -> (saltado)\n", nombre_paso(k, Idioma::es));
            asig_saltar(&g.a, t);
            g.ev = ASIG_EV_SALTADO, g.ev_paso = k, g.t_ev = t;
            avanzar(); /* por si era el último */
        }
        return 1;
    case Vista::Revisar: {
        /* filas: 0-7 columna izquierda, 8-15 derecha, luego Guardar y Descartar */
        int f = g.fila;
        if (nav & EM_ARRIBA) f = f >= ASIG_PASOS ? ASIG_PASOS / 2 - 1 : (f % 8 == 0 ? f : f - 1);
        else if (nav & EM_ABAJO) f = f >= ASIG_PASOS ? f : (f % 8 == 7 ? FILA_GUARDAR : f + 1);
        else if (nav & EM_IZQ) f = f >= ASIG_PASOS ? FILA_GUARDAR : (f >= 8 ? f - 8 : f);
        else if (nav & EM_DER) f = f >= ASIG_PASOS ? FILA_DESCARTAR : (f < 8 ? f + 8 : f);
        else if (nav & EM_ACEPTAR) {
            if (f == FILA_GUARDAR) guardar();
            else if (f == FILA_DESCARTAR) a_lista(TextoId::ea_aviso_descartado);
            else {
                asig_repetir(&g.a, f, t);
                entrada_sdl_capturar(g.m.id);
                g.v = Vista::Capturando;
            }
            return 1;
        } else if (nav & EM_VOLVER) {
            if (f == FILA_DESCARTAR) a_lista(TextoId::ea_aviso_descartado);
            else g.fila = FILA_DESCARTAR;
            return 1;
        } else {
            return 0;
        }
        g.fila = f;
        return 1;
    }
    case Vista::Hecho:
        if (nav & (EM_ACEPTAR | EM_VOLVER)) return a_lista(), 1;
        return 0;
    }
    return 0;
}

extern "C" void ea_dibujar(const SobreMarco* m) {
    (void)m; /* el menú ya ha puesto la ventana, la fuente y la escala de la interfaz */
    avanzar();
    switch (g.v) {
    case Vista::Lista: vista_lista(); break;
    case Vista::Preparado: vista_preparado(); break;
    case Vista::Capturando: vista_capturando(); break;
    case Vista::Revisar: vista_revisar(); break;
    case Vista::Hecho: vista_hecho(); break;
    }
}

/* SOLO PRUEBAS (no está en entreno.h): la vista (0 lista, 1 preparado, 2 capturando, 3 revisar, 4 hecho), el paso y la fase de la
 * máquina de estados, para que port/tests/test_entreno_asistente.cpp componga una imagen por cada paso. */
extern "C" void ea_prueba_estado(int* vista, int* paso, int* fase) {
    *vista = static_cast<int>(g.v), *paso = g.a.paso, *fase = g.a.fase;
}
#endif /* SCON4_SDL */
