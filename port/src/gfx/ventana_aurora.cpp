/* RKO (22/10/26 19:11) — T7.2: adaptador de aurora para la ventana del port (ventana_aurora.h).
 * RKO (05/11/26 17:47) — T7.14 (B): el host del bucle real (el diseño, el ritmo y los eventos, en la cabecera de ventana.c). Se
 * fue el borrado a un color de T7.2: cada frame es la FIFO del juego por gxtrad (como hsdview.cpp y gx_backend_aurora). Lo común
 * con dffview y hsdview (arranque con la carpeta de datos, la oculta, el frame sin superficie, las capturas, el reloj) es
 * aurora_comun.{hpp,cpp}. Usa cabeceras internas de aurora 8e356df (lib/: gx/fifo.hpp, window.hpp, webgpu/gpu.hpp): revisarlo al
 * cambiar el SHA de aurora (docs/f7/ventana.md §5).
 *
 * Todo lo de aquí corre en el hilo principal: va_iniciar antes de gos_run_main (en su pila) y va_frame/va_terminar en la pila del
 * host (gos_host_call), con el juego parado. Nada escribe en la RAM de consola: gxtrad solo la lee y aurora la lee en su hilo de
 * la FIFO, que aurora_end_frame espera (drain) antes de volver.
 * RKO (07/11/26 08:20) — T7.19 (B): la prueba en directo del estado de GX serializable (estado_gx.h; imagen.md §3.6), solo con
 * SCON4_VENTANA_ESTADO_PRUEBA=N:K[:P] (sin la variable no cambia nada). En la copia P (opcional, P < N) guarda un estado «viejo». Al
 * terminar la copia N: guarda su estado en bytes, cambia a un traductor NUEVO (sin ids, versiones ni arrays), con P reemite a aurora
 * el estado viejo (aurora queda con otro registro y otras TLUT) y pone en el traductor el de N leído de los bytes, sin emitir. Las
 * copias N+1..N+K van en modo análisis (gxtrad_analizar: registro y TLUT, nada a aurora; esos frames salen sin dibujos) y, al
 * terminar la N+K (la N si K = 0), reemite el estado al que se ha llegado: va dentro de ese frame de aurora porque aurora toma el
 * color y la Z de borrado del frame siguiente al EMPEZARLO (lib/gfx/recording.cpp, begin_recording). Desde la copia N+K+1 la imagen
 * tiene que salir bit a bit como sin la variable (capturas con SCON4_VENTANA_CAPTURAS/LOTE), salvo lo que lea copias del EFB hechas
 * en N+1..N+K (no se dibujan). Nada toca la RAM de consola ni el tiempo virtual: el juego no lo ve.
 * RKO (11/11/26 19:55) — T7.21a (B): la capa de interfaz sobre la imagen (sobre.h; interfaz.cpp), solo si iz_iniciar dice que hay algo que
 * hacer (g.sobre; si no, ni una llamada de más). En cada frame, tras gxtrad_frame: iz_frame (el marco y los dibujos de ImGui, que
 * aurora pinta en la pasada de la superficie: nunca en el EFB) y, si la pausa puede necesitarla (fuente «vivo»), la copia de
 * pantalla guardada (ac::guardar_copia: una copia del EFB más, sin borrar; con el antiparpadeo ya está hecha). va_pausa hace los
 * frames de la pausa del port con esa copia (GX_AURORA_PRESENT_COPY) y la interfaz encima. Con la oculta, ImGui recibe el tamaño de
 * ventana fingido de SCON4_VENTANA_SOBRE_TAM y, con SCON4_VENTANA_SOBRE_CAPTURAS, lo dibujado se compone por software sobre cada
 * captura cuando llega (DIR/<base>_fNNN_sobre.png; la canónica no se toca).
 * RKO (13/11/26 07:39) — T7.22b (A): la imagen panorámica 16:9 sin tocar el juego (gxtrad_ancho en gxtrad.h; el EFB físico, aurora_comun.cpp «16:9»).
 * Con eo_opciones()->formato = 1 (entreno.ini [pantalla] formato o SCON4_VENTANA_FORMATO, que lee eo_cargar), al empezar cada frame del
 * juego el EFB físico se pone a 16:9 (ajustar_formato) y gxtrad recibe k = (640/480)·(alto/ancho) del EFB que hay de verdad; las
 * capturas pasan a 853×480. Un cambio desde el menú (en la pausa) se aplica al empezar el siguiente frame del juego. En 4:3 sin haber
 * pasado por 16:9, ni una llamada de más.
 * RKO (24/11/26 19:25) — T8.27 (C): la Steam Deck (tools/deck/scon4.sh). SCON4_VENTANA_COMPLETA=1 arranca a pantalla completa (con gamescope, el
 * modo Juego, la ventana pasa a 1280×800 y el EFB se rasteriza a esa resolución: sin esto, aurora pide 1280×960 y gamescope la reduce
 * a 1067×800). SCON4_VENTANA_RATON=0 apaga el ratón y el tacto (una capa de entrada de aurora por encima de la de ImGui que los
 * captura y oculta el puntero, más ImGuiConfigFlags_NoMouse): Steam Input, por defecto, hace del panel táctil derecho de la Deck un
 * ratón, y un roce movía el puntero sobre el menú. Ninguna de las dos toca el juego ni las capturas. */
#include "ventana_aurora.h"

#include "aurora_comun.hpp"
#include "entreno.h"   /* RKO (13/11/26 07:39) — T7.22b (A): eo_opciones()->formato (4:3 / 16:9) */
#include "estado_gx.h" /* RKO (07/11/26 08:20) — T7.19 (B) */
#include "gxtrad.h"
#include "interfaz.h" /* RKO (11/11/26 19:55) — T7.21a (B): la capa de interfaz (lo interno de B) */
#include "sobre.h"    /* RKO (11/11/26 19:55) — T7.21a (B): el contrato de la capa (iz_iniciar, iz_frame, iz_terminar) */
#include "vblank.h" /* RKO (11/11/26 14:16) — T7.20 (B): el ritmo con vsync */

#include <aurora/aurora.h>
#include <aurora/event.h>
#include <imgui.h>         /* RKO (24/11/26 19:25) — T8.27 (C): ImGuiConfigFlags_NoMouse */
#include <aurora/input.hpp> /* RKO (24/11/26 19:25) — T8.27 (C): la capa que se come el ratón (SCON4_VENTANA_RATON=0) */

#include "gx/fifo.hpp"    /* interna de aurora (lib/gx): la FIFO que lee su procesador de órdenes */
#include "webgpu/gpu.hpp" /* resize_swapchain (eventos compartidos con el visor) */
#include "window.hpp"     /* is_presentable, is_paused, get_window_size */

#include <SDL3/SDL_events.h>
#include <SDL3/SDL_mouse.h> /* RKO (24/11/26 19:25) — T8.27 (C): SDL_HideCursor */
#include <SDL3/SDL_filesystem.h>
#include <SDL3/SDL_video.h>

#include <algorithm>
#include <atomic>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <string>
#include <vector>

namespace {

constexpr uint32_t LOTE_MAX = 1u << 22; /* copias (~19 h a 59,94 Hz) */
constexpr uint16_t AURORA_DIBUJOS_BLOQUEANTES = 0x0042; /* GX_AURORA_SET_DRAWS_BLOCKING (macro de aurora) */

enum Res : uint8_t { R_PRESENTADO = 0, R_DIBUJADO = 1, R_SALTADO = 2, R_CERRAR = 3 };

struct Muestra {
    int64_t llegada = 0; /* entra el frame (el juego acaba de cerrarlo) */
    int64_t limite = 0;  /* instante previsto por el limitador (0: sin limitador, primer frame o reanclaje) */
    int64_t desp = 0;    /* tras la espera: empieza aurora_end_frame (la presentación) */
    int64_t fin = 0;     /* vuelta al juego */
    int64_t copia = 0;
    uint32_t n = 0, retrace = 0, logico = 0, bytes = 0;
    int32_t escena = 0;
    uint32_t juego_us = 0, trad_us = 0, aurora_us = 0;
    /* RKO (11/11/26 14:00) — T7.20 (A): la espera del limitador (entera: dormir + activa; y solo la activa) y el tiempo de CPU del
     * hilo principal desde la vuelta anterior (CLOCK_THREAD_CPUTIME_ID: juego + gxtrad + aurora + espera activa) */
    uint32_t espera_us = 0, activa_us = 0, cpu_us = 0;
    /* RKO (11/11/26 14:16) — T7.20 (B): con vsync (vblank.c), el vblank previsto de la ranura, la ranura y las que se ha corrido */
    int64_t vblank = 0, ranura = -1;
    int32_t salto = 0;
    int8_t rc = 0;
    uint8_t res = 0, reancla = 0;
    uint32_t sobre_us = 0; /* RKO (11/11/26 19:55) — T7.21a (B): la capa de interfaz en este frame (iz_frame + la copia guardada); 0 sin ella */
};

struct Estado {
    VaOpciones op{};
    bool listo = false;
    std::atomic<int> cerrar{0}, redimensionar{0}; /* del vigilante de eventos */
    SDL_WindowID win = 0;
    GxTrad tr{};
    bool resinc = false, bloqueo = false;
    bool filtro = false; /* RKO (06/11/26 16:55) — T7.17 (B): GX_AURORA_SET_COPY_FILTER ya mandado (SCON4_VENTANA_ANTIPARPADEO) */
    ac::Capturas cap;
    std::vector<uint8_t> lote;
    uint32_t lote_ultimo = 0;
    /* limitador por el retrace virtual */
    bool anclado = false;
    int64_t ancla = 0;
    uint32_t r0 = 0, reanclas = 0;
    int64_t fin_ant = 0;
    int64_t cpu_ant = 0; /* RKO (11/11/26 14:00) — T7.20 (A): CPU del hilo principal a la vuelta anterior */
    std::vector<Muestra> m;
    /* cifras */
    uint32_t frames_error = 0, err_pos = 0;
    int err_rc = 0;
    int64_t err_copia = 0;
    uint64_t bytes = 0, ordenes = 0, dibujos = 0;
    GxTradStats st{};
    /* RKO (07/11/26 08:20) — T7.19 (B): SCON4_VENTANA_ESTADO_PRUEBA=N:K[:P] (ver la cabecera) */
    struct {
        bool activa = false;
        int64_t n = -1, k = 0, p = -1;
        uint8_t viejo[ESTADO_GX_TAM], bytes[ESTADO_GX_TAM];
        bool hay_viejo = false;
        int64_t ns_guardar = 0, ns_cargar = 0, ns_restaurar = 0, ns_analizar = 0;
        uint32_t analizados = 0, bytes_reemitidos = 0;
    } ep;
    /* RKO (11/11/26 19:55) — T7.21a (B): la capa de interfaz (sobre.h) */
    bool sobre = false;        /* iz_iniciar dijo que hay algo que hacer */
    bool hay_guardada = false; /* ya hay una copia de pantalla que la pausa puede presentar */
    int64_t ult_copia = -1;    /* la copia (frame de SCON4_GXFIFO_LOG) que está en pantalla */
    uint32_t ult_n = 0;
    int64_t pausa_leida = -2;  /* pruebas: la última copia cuya copia guardada se leyó en una pausa (una por imagen) */
    uint32_t pausas = 0;       /* frames de pausa presentados (o dibujados sin presentar) */
    int64_t ns_pausas = 0, ns_pausa_empezar = 0, ns_pausa_terminar = 0; /* en total; eventos + empezar; aurora_end_frame */
    /* RKO (13/11/26 07:39) — T7.22b (A): el formato (ajustar_formato) */
    bool ancho = false, ancho_visto = false;
    uint32_t efb_pedido_w = 0, efb_pedido_h = 0, efb_visto_w = 0, efb_visto_h = 0, efb_cambios = 0, efb_fallos = 0;
    uint32_t frames_ancho = 0;
    int64_t ancho_imagen_copia = -1; /* la primera copia con GxTradStats.ancho_imagen */
    int64_t ancho_uvno_copia = -1, ancho_uvno_ult = -1; /* la primera y la última copia con lecturas de la copia de pantalla sin corregir */
    /* RKO (24/11/26 21:16) — T8.27 (C) (2): el aspecto del EFB físico de la imagen ancha (aspecto_ancho): fijo (SCON4_VENTANA_ASPECTO; 0 = el de la
     * ventana) y el de la última imagen del juego (la pausa la presenta con ese, no con el de la ventana nueva) */
    float aspecto_fijo = 0.f, aspecto_imagen = 0.f;
};
Estado g;

void descartar(void*, const void*, uint32_t) {}

const char* nombre_rc(int rc) {
    switch (rc) {
    case GXDEC_OK: return "bien";
    case GXDEC_ERR_OPCODE: return "opcode desconocido";
    case GXDEC_ERR_CORTA: return "orden cortada";
    case GXDEC_ERR_MEMORIA: return "fuera de la RAM";
    case GXDEC_ERR_DL_ANIDADA: return "DL anidada";
    default: return "?";
    }
}

void sumar(GxTradStats& a, const GxTradStats& b) {
    a.arrays += b.arrays, a.texobj += b.texobj, a.tlut += b.tlut, a.copias += b.copias;
    a.xf_reescritas += b.xf_reescritas, a.dibujos_recortados += b.dibujos_recortados, a.dibujos_quitados += b.dibujos_quitados;
    a.tlut_sin_ranura += b.tlut_sin_ranura, a.tex_fuera += b.tex_fuera, a.lod_corregidos += b.lod_corregidos;
    a.bytes_hash += b.bytes_hash;
    for (int i = 0; i < 3; i++) a.ancho_dib[i] += b.ancho_dib[i]; /* RKO (13/11/26 07:39) — T7.22b (A) */
    a.ancho_reemit += b.ancho_reemit, a.ancho_uv += b.ancho_uv, a.ancho_uv_no += b.ancho_uv_no, a.ancho_frames_menu += b.ancho_frames_menu;
    for (int i = 0; i < 4; i++) a.ancho_uv_por[i] += b.ancho_uv_por[i];
    a.ancho_imagen += b.ancho_imagen;
    a.ancho_hud_estirado += b.ancho_hud_estirado, a.ancho_estirados += b.ancho_estirados; /* RKO (13/11/26 20:56) — T7.24a (A) */
}

/* El vigilante (SDL_AddEventWatch): ve cada evento al entrar en la cola, lo saque quien lo saque (ventana.c, «EVENTOS»). Solo
 * apunta; corre en el hilo que bombea (el principal). */
bool SDLCALL vigilante(void*, SDL_Event* e) {
    switch (e->type) {
    case SDL_EVENT_QUIT: g.cerrar = 1; break;
    case SDL_EVENT_WINDOW_CLOSE_REQUESTED:
        if (e->window.windowID == g.win) g.cerrar = 1;
        break;
    case SDL_EVENT_WINDOW_PIXEL_SIZE_CHANGED:
    case SDL_EVENT_WINDOW_DISPLAY_SCALE_CHANGED:
        if (e->window.windowID == g.win) g.redimensionar = 1;
        break;
    default: break;
    }
    return true;
}

/* Eventos al principio del frame: aurora_update si es la única que lee la cola y la ventana no está oculta; si no, bombear. */
void eventos() {
    const bool solo_bombear = g.op.visor || g.op.oculta || aurora::window::is_paused();
    if (!solo_bombear) {
        for (const AuroraEvent* ev = aurora_update(); ev && ev->type != AURORA_NONE; ++ev)
            if (ev->type == AURORA_EXIT) g.cerrar = 1;
        g.redimensionar = 0; /* aurora_update ya ha rehecho la cadena de intercambio */
        return;
    }
    SDL_PumpEvents();
    if (g.redimensionar.exchange(0) && !g.op.oculta) { /* lo que haría window::resize_swapchain (estática en aurora) */
        const AuroraWindowSize ws = aurora::window::get_window_size();
        aurora::webgpu::resize_swapchain(ws.fb_width, ws.fb_height, ws.native_fb_width, ws.native_fb_height);
    }
}

/* Empieza el frame de aurora: con superficie si se puede presentar; si no (oculta, minimizada), sin ella (aurora_comun), y se
 * dibuja igual. false = no hay frame (no debería pasar: frame de gfx o superficie que no se rehace).
 * RKO (11/11/26 19:55) — T7.21a (B): con la oculta y la capa de interfaz, ImGui recibe el tamaño de ventana fingido (SCON4_VENTANA_SOBRE_TAM) */
bool empezar(uint8_t& res) {
    const bool visible = !g.op.oculta && aurora::window::is_presentable() && !aurora::window::is_paused();
    bool ok;
    uint32_t fw = 0, fh = 0;
    if (visible) ok = aurora_begin_frame();
    else if (g.sobre && iz_tam_fingido(&fw, &fh)) {
        AuroraWindowSize ws = aurora::window::get_window_size();
        ws.width = ws.native_fb_width = fw, ws.height = ws.native_fb_height = fh;
        ok = ac::empezar_frame(true, &ws);
    } else ok = ac::empezar_frame(true);
    res = !ok ? R_SALTADO : visible ? R_PRESENTADO : R_DIBUJADO;
    return ok;
}

/* Espera hasta t; las largas (cargas sin copias), a trozos bombeando eventos para que la ventana siga respondiendo.
 * RKO (11/11/26 14:00) — T7.20 (A): el último tramo con la espera híbrida (ac::esperar_preciso: dormir hasta t − margen y girar
 * el resto); devuelve los ns de espera activa. */
int64_t esperar_hasta(int64_t t) {
    for (;;) {
        const int64_t ahora = ac::reloj_ns();
        if (ahora >= t || g.cerrar) return 0;
        if (t - ahora <= 2 * ac::PERIODO_NS) return ac::esperar_preciso(t);
        ac::dormir_hasta(ahora + 8000000LL);
        SDL_PumpEvents();
    }
}

/* RKO (13/11/26 07:39) — T7.22b (A): el formato de la imagen, al empezar cada frame del juego (fuera del frame de aurora). eo_opciones()->formato:
 * 0 = 4:3, 1 = 16:9 (el menú lo cambia en la pausa; se aplica aquí, en el siguiente frame del juego). El EFB físico se pone al tamaño del
 * formato si no lo tiene (aurora lo rehace a 4:3 cuando cambia la ventana: aquí se vuelve a poner; un intento por cambio, para no
 * sincronizar la GPU en cada frame si no se puede, p. ej. minimizada). Devuelve el k para gxtrad, del EFB que hay de verdad: si no se
 * pudo poner a 16:9, k = 1 y la imagen sale como en 4:3. */
/* RKO (24/11/26 21:16) — T8.27 (C) (2): el aspecto de la imagen «ancha». Visto en la Deck (modo Escritorio, 1280×800 = 16:10): con 16:9 fijo, la imagen
 * quedaba en 1280×720 con franjas de 40 px arriba y abajo y las pantallas que siguen en 4:3 (título, menús, selección: el 4:3 central)
 * en 960×720, con el marco por los cuatro lados: «encogida». Ahora, con la ventana visible y su escala (la de siempre al jugar), el EFB
 * físico toma el aspecto de la VENTANA si está entre 16:10 y 16:9 (la Deck: 1280×800 entero; el 4:3 central, 1067×800 a toda la altura;
 * la escena, más ancha que en 4:3 con k = (640/480)·(800/1280) = 0,833); fuera de ese margen, 16:9 como antes (una ventana más estrecha
 * que 16:10, p. ej. la de 1280×960 de aurora, sigue con su 16:9 con franjas; una más ancha que 16:9, también). Se recalcula en cada frame
 * del juego (ajustar_formato), así que F11 y los cambios de tamaño se adaptan solos. gxtrad recibe k del EFB que hay de verdad (sin
 * cambios). Con la oculta o una escala fija (pruebas, capturas, referencias) sigue en 16:9 salvo SCON4_VENTANA_ASPECTO=W:H (pruebas:
 * el aspecto que tendría una ventana; entre 4:3 y 16:9), que también fija el de la visible. */
float aspecto_ancho() {
    if (g.aspecto_fijo > 0.f) return g.aspecto_fijo;
    if (g.op.oculta || g.op.escala > 0.f) return ac::ASPECTO_169;
    const AuroraWindowSize ws = aurora::window::get_window_size();
    if (ws.native_fb_width == 0 || ws.native_fb_height == 0) return ac::ASPECTO_169;
    const float a = (float)ws.native_fb_width / (float)ws.native_fb_height;
    return a >= 1.6f - 1e-3f && a <= ac::ASPECTO_169 ? a : ac::ASPECTO_169;
}

/* RKO (13/11/26 09:20) — T7.22b (R): forzar = 0 | 1: ese formato (el de la imagen parada, desde va_pausa) en vez del del menú.
 * RKO (24/11/26 21:16) — T8.27 (C) (2): desde va_pausa, también con el aspecto de la imagen parada (aspecto_imagen), no con el de la ventana */
float ajustar_formato(int forzar = -1) {
    const bool ancho = forzar >= 0 ? forzar == 1 : eo_opciones()->formato == 1;
    if (!ancho && !g.ancho_visto) return 1.f;
    if (ancho != g.ancho || !g.ancho_visto) {
        std::fprintf(stderr, "scon4: ventana: formato %s\n", ancho ? "16:9 (escena a lo ancho, HUD en el 4:3 central)" : "4:3");
        ac::ancho_captura(!ancho ? ac::CAP_ANCHO : g.aspecto_fijo > 0.f ? (uint32_t)std::lround(480.f * g.aspecto_fijo) : ac::CAP_ANCHO_169);
        g.ancho = ancho, g.ancho_visto = true;
        g.efb_pedido_w = g.efb_pedido_h = 0;
    }
    uint32_t w = 0, h = 0, fw = 0, fh = 0;
    /* RKO (24/11/26 21:16) — T8.27 (C) (2): el aspecto de la ventana entre 16:10 y 16:9 (aspecto_ancho); en la pausa, el de la imagen parada */
    const float asp = forzar >= 0 && g.aspecto_imagen > 0.f ? g.aspecto_imagen : aspecto_ancho();
    if (ancho && forzar < 0) {
        if (std::fabs(asp - g.aspecto_imagen) > 1e-4f && std::fabs(asp - ac::ASPECTO_169) > 1e-4f)
            std::fprintf(stderr, "scon4: ventana: imagen ancha a %.4f (%s; 16:9 = 1,7778)\n", asp,
                         g.aspecto_fijo > 0.f ? "SCON4_VENTANA_ASPECTO" : "el de la ventana");
        g.aspecto_imagen = asp;
    }
    ac::tam_efb(ancho ? asp : 0.f, g.op.escala, w, h);
    ac::efb_actual(fw, fh);
    if ((fw != w || fh != h) && (w != g.efb_pedido_w || h != g.efb_pedido_h || fw != g.efb_visto_w || fh != g.efb_visto_h)) {
        const bool ok = ac::poner_efb(w, h, g.op.oculta != 0);
        g.efb_pedido_w = w, g.efb_pedido_h = h;
        ac::efb_actual(fw, fh);
        g.efb_visto_w = fw, g.efb_visto_h = fh;
        g.efb_cambios++;
        if (!ok && g.efb_fallos++ < 5)
            std::fprintf(stderr, "scon4: ventana: no se pudo poner el EFB a %u×%u (queda en %u×%u)\n", w, h, fw, fh);
    }
    if (!ancho || fw == 0 || fh == 0) return 1.f;
    return (float)ac::CAP_ANCHO / (float)ac::CAP_ALTO * (float)fh / (float)fw;
}

/* El limitador por el reloj virtual de VI (ventana.c, «RITMO»): la copia del retrace r, en ancla + (r − r0) · periodo. */
void limitar(uint32_t retrace, Muestra& s) {
    if (!g.op.ritmo) return;
    const int64_t ahora = ac::reloj_ns();
    /* RKO (11/11/26 14:16) — T7.20 (B): con vsync, el reloj virtual atado a los vblank del monitor (vblank.c: la ranura del retrace y
     * su instante, vblank − margen; las copias de más en el mismo retrace, las tardías y los reanclajes los lleva vblank.c). La espera
     * es la misma. */
    if (g.op.vsync) {
        VbDecision d;
        vb_limite(retrace, ahora, &d);
        if (d.reancla && g.anclado) g.reanclas++;
        g.anclado = true;
        s.reancla = d.reancla, s.vblank = d.vblank, s.ranura = d.ranura, s.salto = d.salto;
        s.limite = d.objetivo;
        if (ahora < d.objetivo) s.activa_us = (uint32_t)(esperar_hasta(d.objetivo) / 1000);
        return;
    }
    if (!g.anclado || retrace < g.r0) {
        g.anclado = true, g.ancla = ahora, g.r0 = retrace;
        s.reancla = 1;
        return;
    }
    const int64_t t = g.ancla + ac::limite_ns(retrace - g.r0);
    if (ahora < t) {
        s.limite = t;
        s.activa_us = (uint32_t)(esperar_hasta(t) / 1000); /* RKO (11/11/26 14:00) — T7.20 (A) */
    } else if (ahora - t > 2 * ac::PERIODO_NS) { /* muy atrás: se reancla en vez de recuperar a ráfagas */
        g.ancla = ahora, g.r0 = retrace, g.reanclas++;
        s.reancla = 1;
    } else {
        s.limite = t; /* algo tarde, dentro de margen: se presenta ya */
    }
}

/* ------------------------------------------------------------------ informe ---- */
void resumen(const char* nombre, std::vector<int64_t> v, double div = 1e3, const char* ud = "µs") {
    if (v.empty()) return;
    double s = 0;
    for (const int64_t x : v) s += (double)x;
    std::sort(v.begin(), v.end());
    const size_t n = v.size();
    std::fprintf(stderr, "  %-34s media %9.1f  p50 %9.1f  p99 %9.1f  máx %9.1f  mín %9.1f  (%s, %zu)\n", nombre, s / n / div,
                 v[n / 2] / div, v[n * 99 / 100] / div, v[n - 1] / div, v[0] / div, ud, n);
}

void informe() {
    const std::vector<Muestra>& m = g.m;
    if (m.empty()) {
        std::fprintf(stderr, "scon4: ventana: ningún frame\n");
        return;
    }
    uint32_t por_res[4] = {}, r0 = 0, r1 = 0, r2 = 0;
    for (const Muestra& s : m) por_res[s.res & 3]++;
    /* ritmo: entre frames seguidos sin reanclaje, retraces virtuales por segundo real y el intervalo de los que avanzan 1 */
    std::vector<int64_t> paso1, desv, retraso, juego, trad, aur;
    double suma_t = 0, suma_r = 0;
    for (size_t i = 1; i < m.size(); i++) {
        const Muestra &a = m[i - 1], &b = m[i];
        const uint32_t dr = b.retrace - a.retrace;
        if (dr == 0) r0++;
        else if (dr == 1) r1++;
        else r2++;
        if (b.reancla || b.res == R_CERRAR) continue;
        suma_t += (double)(b.desp - a.desp), suma_r += dr;
        if (dr == 1) {
            paso1.push_back(b.desp - a.desp);
            const int64_t d = b.desp - a.desp - 16683333LL;
            desv.push_back(d < 0 ? -d : d);
        }
        if (b.limite) retraso.push_back(b.desp - b.limite);
    }
    for (size_t i = 0; i < m.size(); i++) {
        if (i) juego.push_back((int64_t)m[i].juego_us * 1000);
        trad.push_back((int64_t)m[i].trad_us * 1000);
        aur.push_back((int64_t)m[i].aurora_us * 1000);
    }
    std::fprintf(stderr,
                 "scon4: ventana: %zu frames (%u presentados, %u dibujados sin presentar, %u saltados%s); copias por retrace: %u en el "
                 "mismo, %u en el siguiente, %u tras ≥ 2 (cargas); %u reanclajes\n",
                 m.size(), por_res[R_PRESENTADO], por_res[R_DIBUJADO], por_res[R_SALTADO], por_res[R_CERRAR] ? ", cerrada" : "", r0,
                 r1, r2, g.reanclas);
    if (g.op.ritmo && suma_t > 0)
        std::fprintf(stderr, "  ritmo: %.4f retraces virtuales por segundo real (objetivo 59,9401) en %.3f s\n", suma_r / (suma_t / 1e9),
                     suma_t / 1e9);
    if (g.op.ritmo && !paso1.empty()) {
        double med = 0, var = 0;
        for (const int64_t x : paso1) med += (double)x;
        med /= (double)paso1.size();
        for (const int64_t x : paso1) var += ((double)x - med) * ((double)x - med);
        std::fprintf(stderr, "  %-34s %.1f µs (desviación típica del intervalo entre copias de retraces seguidos)\n", "temblor",
                     std::sqrt(var / (double)paso1.size()) / 1e3);
    }
    if (g.op.ritmo) { /* sin limitador, los intervalos son los de la simulación: no dicen nada del ritmo */
        resumen("intervalo (retraces seguidos)", paso1);
        resumen("|intervalo − 16683,3 µs|", desv);
        resumen("retraso sobre el límite", retraso);
    }
    resumen("juego (desde la vuelta anterior)", juego);
    resumen("gxtrad", trad);
    resumen("aurora (eventos, empezar, terminar)", aur);
    /* RKO (11/11/26 14:00) — T7.20 (A): coste de CPU del hilo principal (por segundo de reloj, desde la vuelta del primer frame) y,
     * con el limitador, cuánto es espera activa (SCON4_VENTANA_ESPERA) */
    if (m.size() > 1 && m.back().fin > m[0].fin) {
        double cpu = 0, act = 0;
        for (size_t i = 1; i < m.size(); i++) cpu += m[i].cpu_us, act += m[i].activa_us;
        const double seg = (double)(m.back().fin - m[0].fin) / 1e9;
        std::fprintf(stderr, "  CPU del hilo principal: %.1f ms por segundo (%.1f %% de un núcleo)", cpu / 1e3 / seg, cpu / 1e4 / seg);
        if (g.op.ritmo)
            std::fprintf(stderr, "; espera activa (margen %lld µs): %.1f ms por segundo (%.2f %% de un núcleo)",
                         (long long)(ac::espera_margen_ns() / 1000), act / 1e3 / seg, act / 1e4 / seg);
        std::fprintf(stderr, "\n");
    }
    if (g.op.vsync) vb_informe(); /* RKO (11/11/26 14:16) — T7.20 (B) */
    if (g.frames_error)
        std::fprintf(stderr, "  errores de gxdec: %u frames; el primero, %d (%s) en la copia %lld, +%u\n", g.frames_error, g.err_rc,
                     nombre_rc(g.err_rc), (long long)g.err_copia, g.err_pos);
    else
        std::fprintf(stderr, "  errores de gxdec: 0\n");
    const GxTradStats& e = g.st;
    std::fprintf(stderr,
                 "  FIFO: %llu bytes, %llu órdenes, %llu dibujos; gxtrad: LOAD_ARRAYBASE %u, LOAD_TEXOBJ %u, LOAD_TLUT %u, copias %u, XF "
                 "reescritas %u, dibujos recortados %u y quitados %u, TLUT sin ranura %u, texturas fuera %u, LOD corregidos %u\n",
                 (unsigned long long)g.bytes, (unsigned long long)g.ordenes, (unsigned long long)g.dibujos, e.arrays, e.texobj, e.tlut,
                 e.copias, e.xf_reescritas, e.dibujos_recortados, e.dibujos_quitados, e.tlut_sin_ranura, e.tex_fuera, e.lod_corregidos);
    if (g.ancho_visto) { /* RKO (13/11/26 07:39) — T7.22b (A) */
        uint32_t fw = 0, fh = 0;
        ac::efb_actual(fw, fh);
        std::fprintf(stderr,
                     "  16:9: %u frames a lo ancho; EFB físico %u×%u (%u cambios, %u fallidos); dibujos: escena 3D %u, HUD %u, tal cual %u; "
                     "reemisiones %u; copia de pantalla con coordenadas corregidas %u, sin corregir %u (texgen %u, matriz %u, índices %u, "
                     "memoria %u; copias %lld-%lld); frames con una imagen 2D a pantalla entera %u (la primera en la copia %lld) y de menú %u (el "
                     "siguiente a uno de esos)\n",
                     g.frames_ancho, fw, fh, g.efb_cambios, g.efb_fallos, e.ancho_dib[GXTRAD_CLASE_ESCENA], e.ancho_dib[GXTRAD_CLASE_HUD],
                     e.ancho_dib[GXTRAD_CLASE_TAL], e.ancho_reemit, e.ancho_uv, e.ancho_uv_no, e.ancho_uv_por[0], e.ancho_uv_por[1],
                     e.ancho_uv_por[2], e.ancho_uv_por[3], (long long)g.ancho_uvno_copia, (long long)g.ancho_uvno_ult, e.ancho_imagen,
                     (long long)g.ancho_imagen_copia, e.ancho_frames_menu);
        /* RKO (13/11/26 20:56) — T7.24a (A): el marcador estirado */
        if (e.ancho_hud_estirado) std::fprintf(stderr, "  16:9: marcador estirado en %u frames (%u dibujos del HUD tal cual)\n", e.ancho_hud_estirado, e.ancho_estirados);
    }
    if (g.op.capturas) std::fprintf(stderr, "  capturas: %u escritas, %u perdidas\n", g.cap.ok, g.cap.mal);
    if (g.sobre) { /* RKO (11/11/26 19:55) — T7.21a (B): lo que cuesta la capa de interfaz */
        uint32_t nf = 0, nl = 0;
        uint64_t uf = 0, ul = 0;
        iz_cifras(&nf, &uf, &nl, &ul);
        std::vector<int64_t> sobre;
        for (const Muestra& s : m) sobre.push_back((int64_t)s.sobre_us * 1000);
        resumen("interfaz (dibujos + copia guardada)", sobre);
        std::fprintf(stderr, "  interfaz: %u frames con dibujos (%.1f µs de media, solo los dibujos); %u frames lógicos (%.1f µs de media: "
                             "visor_leer + paneles); %u imágenes de pausa (%.1f µs de media: %.1f eventos y empezar, %.1f terminar)\n",
                     nf, nf ? (double)uf / nf : 0.0, nl, nl ? (double)ul / nl : 0.0, g.pausas, g.pausas ? g.ns_pausas / 1e3 / g.pausas : 0.0,
                     g.pausas ? g.ns_pausa_empezar / 1e3 / g.pausas : 0.0, g.pausas ? g.ns_pausa_terminar / 1e3 / g.pausas : 0.0);
    }
    std::fflush(stderr);
    ac::imprimir_avisos(); /* stdout */
    std::fflush(stdout);

    if (g.op.tsv) {
        FILE* f = std::fopen(g.op.tsv, "w");
        if (!f) {
            std::fprintf(stderr, "scon4: ventana: no puedo escribir %s\n", g.op.tsv);
            return;
        }
        const int64_t t0 = m[0].llegada;
        /* RKO (11/11/26 14:00) — T7.20 (A): espera_us, activa_us y cpu_us al final (las de antes, en su sitio) */
        std::fprintf(f, "n\tcopia\tretrace\tlogico\tescena\tbytes\tllegada_ns\tlimite_ns\tdesp_ns\tfin_ns\tjuego_us\tgxtrad_us\t"
                        "aurora_us\tres\treancla\tgxdec\tespera_us\tactiva_us\tcpu_us\tvblank_ns\tranura\tsalto\tsobre_us\n");
        for (const Muestra& s : m)
            /* RKO (11/11/26 14:16) — T7.20 (B): vblank_ns, ranura y salto al final (−1, −1 y 0 sin vsync)
             * RKO (11/11/26 19:55) — T7.21a (B): sobre_us al final (la capa de interfaz; 0 sin ella; gxtrad_us ya no la incluye) */
            std::fprintf(f, "%u\t%lld\t%u\t%u\t%d\t%u\t%lld\t%lld\t%lld\t%lld\t%u\t%u\t%u\t%u\t%u\t%d\t%u\t%u\t%u\t%lld\t%lld\t%d\t%u\n", s.n,
                         (long long)s.copia, s.retrace, s.logico, s.escena, s.bytes, (long long)(s.llegada - t0),
                         (long long)(s.limite ? s.limite - t0 : -1), (long long)(s.desp - t0), (long long)(s.fin - t0), s.juego_us, s.trad_us,
                         s.aurora_us, s.res, s.reancla, s.rc, s.espera_us, s.activa_us, s.cpu_us,
                         (long long)(s.vblank ? s.vblank - t0 : -1), (long long)s.ranura, s.salto, s.sobre_us);
        std::fclose(f);
    }
}

/* RKO (07/11/26 10:49) — T7.19 (R): las tres funciones de la prueba van dentro del namespace anónimo (antes, con enlace externo en el
 * espacio de nombres global; no son API de ventana_aurora.h) */
/* RKO (07/11/26 08:20) — T7.19 (B): SCON4_VENTANA_ESTADO_PRUEBA (cabecera). ¿Va esta copia en modo análisis? */
bool ep_analizar(int64_t copia) { return g.ep.activa && copia > g.ep.n && copia <= g.ep.n + g.ep.k; }
void ep_sumidero(void* ud, const void* d, uint32_t n) { /* la reemisión, contando sus bytes */
    g.ep.bytes_reemitidos += n;
    ac::sumidero(ud, d, n);
}
/* Al terminar la copia (ya traducida o analizada; dentro de su frame de aurora si ok) */
void ep_despues(const VaFrame* f, bool ok) {
    auto& ep = g.ep;
    if (!ep.activa || f->copia < 0) return;
    EstadoGx e;
    if (f->copia == ep.p) {
        estado_gx_tomar(&g.tr.es, &e);
        ep.hay_viejo = estado_gx_guardar(&e, ep.viejo, sizeof ep.viejo) != 0;
    }
    if (f->copia == ep.n) {
        int64_t t0 = ac::reloj_ns();
        estado_gx_tomar(&g.tr.es, &e);
        estado_gx_guardar(&e, ep.bytes, sizeof ep.bytes);
        ep.ns_guardar = ac::reloj_ns() - t0;
        gxtrad_cerrar(&g.tr); /* traductor NUEVO */
        gxtrad_iniciar(&g.tr, ac::sumidero, nullptr);
        if (ep.hay_viejo && ok) { /* aurora, con el estado viejo: otro registro y otras TLUT (traductor aparte, que se tira) */
            GxTrad viejo; /* en la pila del host (8 MiB): sin estáticos nuevos */
            gxtrad_iniciar(&viejo, ac::sumidero, nullptr);
            if (estado_gx_cargar(&e, ep.viejo, sizeof ep.viejo) == ESTADO_GX_OK) estado_gx_restaurar(&viejo, &e, &f->mem);
            gxtrad_cerrar(&viejo);
        }
        t0 = ac::reloj_ns();
        const int rc = estado_gx_cargar(&e, ep.bytes, sizeof ep.bytes);
        ep.ns_cargar = ac::reloj_ns() - t0;
        if (rc != ESTADO_GX_OK) {
            std::fprintf(stderr, "scon4: ventana: prueba del estado de GX: cargar %d\n", rc);
            ep.activa = false;
            return;
        }
        estado_gx_poner(&g.tr.es, &e);
    }
    if (f->copia == ep.n + ep.k) { /* reemisión, para que el frame siguiente empiece con el estado (color de borrado incluido) */
        if (!ok) { /* sin frame de aurora (minimizada): el siguiente reemite el registro, como siempre (no pasa con la oculta) */
            g.resinc = true;
            std::fprintf(stderr, "scon4: ventana: prueba del estado de GX: la copia %lld no tuvo frame de aurora\n", (long long)f->copia);
            return;
        }
        estado_gx_tomar(&g.tr.es, &e);
        const int64_t t0 = ac::reloj_ns();
        ep.bytes_reemitidos = 0;
        g.tr.sumidero = ep_sumidero;
        estado_gx_restaurar(&g.tr, &e, &f->mem);
        g.tr.sumidero = ac::sumidero;
        ep.ns_restaurar = ac::reloj_ns() - t0;
        std::fprintf(stderr, "scon4: ventana: prueba del estado de GX: %u bytes, guardar %.1f µs, cargar %.1f µs, %u copias analizadas "
                             "(%.1f µs por copia), reemitir %.1f µs (%u bytes a aurora)\n",
                     ESTADO_GX_TAM, ep.ns_guardar / 1e3, ep.ns_cargar / 1e3, ep.analizados,
                     ep.analizados ? ep.ns_analizar / 1e3 / ep.analizados : 0.0, ep.ns_restaurar / 1e3, ep.bytes_reemitidos);
    }
}

/* RKO (11/11/26 19:55) — T7.21a (B): los píxeles de una captura que llega (ac::Capturas::llegada): la capa compone su _sobre.png */
void captura_llegada(const ac::Captura& c, const uint8_t* gx) {
    /* RKO (13/11/26 07:49) — T7.22b (A): con su tamaño (853×480 a 16:9; la de la pausa también, guardar_copia_lectura) */
    iz_captura_tam(c.frame, c.tipo == ac::TipoCaptura::PAUSA, gx, c.ancho, c.alto, g.cap.dir, g.cap.base.c_str());
}

} // namespace

/* ------------------------------------------------------------------ API (ventana_aurora.h) ---- */
extern "C" int va_leer_espera(void) { return ac::leer_espera("scon4: ventana") ? 0 : -1; } /* RKO (11/11/26 17:52) — T7.20 (ORQ) */

/* RKO (24/11/26 19:25) — T8.27 (C): SCON4_VENTANA_COMPLETA y SCON4_VENTANA_RATON (cabecera). 0/1; sin la variable, el valor por defecto; -1 si
 * está mal escrita (con el mensaje). */
static int env_01(const char* nombre, int defecto, int* v) {
    const char* x = std::getenv(nombre);
    *v = defecto;
    if (x == nullptr || *x == '\0') return 0;
    if (std::strcmp(x, "0") == 0 || std::strcmp(x, "1") == 0) {
        *v = x[0] == '1';
        return 0;
    }
    std::fprintf(stderr, "scon4: ventana: %s=%s no vale (0 o 1)\n", nombre, x);
    return -1;
}

namespace raton {
namespace ai = aurora::input;
/* por encima de ImGui (kImGuiLayerPriority = 200): ratón y tacto no llegan a nadie de debajo, y el puntero, oculto */
constexpr int32_t PRIORIDAD = ai::kImGuiLayerPriority + 50;
ai::EventResult evento(const ai::InputEvent& e, void*) {
    return e.payload.is<ai::InputEvent::PointerChanged>() || e.payload.is<ai::InputEvent::Scroll>() ? ai::EventResult::Consume
                                                                                                       : ai::EventResult::Pass;
}
bool captura(const ai::InputSource& f, void*) { return f.kind == ai::InputSource::Kind::Mouse || f.kind == ai::InputSource::Kind::Touch; }
ai::PointerMode modo(void*) { return ai::PointerMode::Hidden; }
ai::LayerId capa = ai::kInvalidLayerId;
} // namespace raton

/* con aurora ya iniciada (ImGui creado): la pantalla completa (solo con la ventana visible) y el ratón apagado */
static void deck_aplicar(const VaOpciones* o, SDL_Window* w, int completa, int raton_si) {
    if (completa && !o->oculta && w != nullptr) {
        /* RKO (24/11/26 21:26) — T8.27 (C) (2): aurora crea la ventana a 1280×960 (o la que deja el escritorio: 1280×718 en KDE con su panel). Antes de
         * pasar a pantalla completa, la ventana al tamaño del modo de escritorio de su pantalla, y SDL_SyncWindow espera a que el
         * compositor (KWin, gamescope) lo aplique: así los eventos de tamaño ya están en la cola cuando el primer frame llama a
         * aurora_update (rehace la superficie y el EFB) y ajustar_formato ve la ventana de verdad (1280×800 en la Deck). */
        const SDL_DisplayMode* dm = SDL_GetDesktopDisplayMode(SDL_GetDisplayForWindow(w));
        if (dm != nullptr && dm->w > 0 && dm->h > 0) SDL_SetWindowSize(w, dm->w, dm->h);
        if (!SDL_SetWindowFullscreen(w, true)) std::fprintf(stderr, "scon4: ventana: SCON4_VENTANA_COMPLETA: %s\n", SDL_GetError());
        else {
            const bool sinc = SDL_SyncWindow(w);
            int pw = 0, ph = 0;
            SDL_GetWindowSizeInPixels(w, &pw, &ph);
            std::fprintf(stderr, "scon4: ventana: a pantalla completa desde el arranque (SCON4_VENTANA_COMPLETA=1): %d×%d píxeles (escritorio %d×%d%s)\n",
                         pw, ph, dm ? dm->w : 0, dm ? dm->h : 0, sinc ? "" : "; SDL_SyncWindow sin confirmar");
        }
    }
    if (!raton_si) {
        raton::capa = aurora::input::register_layer({
            .label = "scon4.sin_raton",
            .priority = raton::PRIORIDAD,
            .onEvent = raton::evento,
            .capturesSource = raton::captura,
            .pointerMode = raton::modo,
        });
        if (ImGui::GetCurrentContext() != nullptr) ImGui::GetIO().ConfigFlags |= ImGuiConfigFlags_NoMouse;
        if (!o->oculta) SDL_HideCursor();
        std::fprintf(stderr, "scon4: ventana: ratón y tacto apagados (SCON4_VENTANA_RATON=0)%s\n",
                     raton::capa == aurora::input::kInvalidLayerId ? ": ¡la capa de entrada no se ha registrado!" : "");
    }
}

extern "C" int va_iniciar(const VaOpciones* o) {
    if (g.listo) return 0;
    g.op = *o;
    int completa = 0, raton_si = 1; /* RKO (24/11/26 19:25) — T8.27 (C): la Deck (cabecera); mal escritas, no se abre nada */
    if (env_01("SCON4_VENTANA_COMPLETA", 0, &completa) != 0 || env_01("SCON4_VENTANA_RATON", 1, &raton_si) != 0) return -1;
    if (const char* x = std::getenv("SCON4_VENTANA_ASPECTO"); x && *x) { /* RKO (24/11/26 21:16) — T8.27 (C) (2): aspecto_ancho */
        unsigned aw = 0, ah = 0;
        char sobra = 0;
        const float a = std::sscanf(x, "%u:%u%c", &aw, &ah, &sobra) == 2 && ah ? (float)aw / (float)ah : 0.f;
        if (!(a >= 4.f / 3.f - 1e-4f && a <= ac::ASPECTO_169 + 1e-4f)) {
            std::fprintf(stderr, "scon4: ventana: SCON4_VENTANA_ASPECTO=%s no vale (W:H entre 4:3 y 16:9, p. ej. 16:10)\n", x);
            return -1;
        }
        g.aspecto_fijo = a;
    }
    float escala = o->escala;
    /* RKO (06/11/26 21:11) — T7.18 (A): SCON4_VENTANA_CAPTURA_REDUCCION=caja|punto y SCON4_VENTANA_CAPTURA_NATIVA=0|1|solo
     * (aurora_comun.cpp, «capturas»); solo con capturas */
    if (o->capturas && !ac::modo_captura_entorno("scon4: ventana", g.cap.modo)) return -1;
    /* RKO (06/11/26 21:11) — T7.18 (A): con SCON4_VENTANA_CAPTURA_NATIVA=solo (sin canónica, que es la que pide escala 1 para
     * compararse) la escala por defecto es la de sin capturas: 1 oculta y la de la ventana visible, lo que ve el usuario */
    if (escala < 0.f) escala = o->oculta || (o->capturas && g.cap.modo.canonica) ? 1.f : 0.f;
    else if (o->capturas && escala != 1.f && g.cap.modo.canonica)
        /* RKO (05/11/26 20:26) — T7.14 (R): antes decía «los 640×480 de arriba a la izquierda del EFB»; medido a 1,4708 (combate
         * de SG4JDA), la captura es la imagen entera reducida a 640×480 (la copia del EFB va por el rectángulo lógico), igual
         * bit a bit que dffview --escala 1.4708 y con SSIM 0,93 frente a Dolphin.
         * RKO (06/11/26 21:11) — T7.18 (A): la reducción ya está fijada (caja por defecto; aurora_comun.cpp) */
        std::fprintf(stderr, "scon4: ventana: SCON4_VENTANA_ESCALA=%g con capturas: la canónica sale reducida a 640×480 desde el EFB "
                             "escalado por %s (no es la de escala 1 bit a bit; para comparar con Dolphin, escala 1; la imagen "
                             "a la resolución interna, SCON4_VENTANA_CAPTURA_NATIVA=1)\n", escala, ac::nombre_reduccion(g.cap.modo.reduccion));
    g.op.escala = escala;
    if (o->capturas) {
        if (!ac::expandir_lote(o->lote, LOTE_MAX, g.lote, g.lote_ultimo)) {
            std::fprintf(stderr, "scon4: ventana: SCON4_VENTANA_LOTE=%s mal escrito («0,30,60» o «0-600/30»; copias desde 0)\n", o->lote);
            return -1;
        }
        g.lote.resize(g.lote_ultimo + 1);
        if (!SDL_CreateDirectory(o->capturas)) {
            std::fprintf(stderr, "scon4: ventana: no puedo crear %s: %s\n", o->capturas, SDL_GetError());
            return -1;
        }
        g.cap.prog = "scon4: ventana", g.cap.dir = o->capturas, g.cap.base = o->base ? o->base : "scon4";
    }
    if (o->tsv) { /* que una ruta mala se vea ya, no al salir */
        FILE* f = std::fopen(o->tsv, "w");
        if (!f) {
            std::fprintf(stderr, "scon4: ventana: no puedo escribir %s\n", o->tsv);
            return -1;
        }
        std::fclose(f);
    }
    ac::Arranque a;
    a.prog = "scon4: ventana", a.app = "Rōnin IV", /* RKO (17/12/26 18:49) — el título de la ventana: el proyecto se llama Rōnin IV (monitor.c lo busca igual) */ a.datos = o->datos, a.datos_defecto = "scon4-ventana";
    a.oculta = o->oculta != 0, a.escala = escala;
    a.vsync = o->vsync != 0; /* RKO (11/11/26 14:16) — T7.20 (B) */
    /* RKO (13/11/26 07:39) — T7.22b (A): con el 16:9 desde el arranque, el EFB físico ya a 16:9 (con la oculta no se puede rehacer sin superficie) y
     * las capturas a 853×480; los cambios después, en ajustar_formato */
    if (eo_opciones()->formato == 1) a.aspecto = ac::ASPECTO_169, ac::ancho_captura(ac::CAP_ANCHO_169);
    /* RKO (24/11/26 21:16) — T8.27 (C) (2): SCON4_VENTANA_ASPECTO=W:H (aspecto_ancho): la imagen ancha a ese aspecto también con la oculta; la canónica, a
     * round(480·W/H)×480 */
    if (g.aspecto_fijo > 0.f && eo_opciones()->formato == 1)
        a.aspecto = g.aspecto_fijo, ac::ancho_captura((uint32_t)std::lround(480.f * g.aspecto_fijo));
    AuroraInfo info{};
    if (!ac::iniciar(a, &info)) return -1;
    deck_aplicar(o, info.window, completa, raton_si); /* RKO (24/11/26 19:25) — T8.27 (C) */
    g.win = SDL_GetWindowID(info.window);
    if (!SDL_AddEventWatch(vigilante, nullptr)) std::fprintf(stderr, "scon4: ventana: SDL_AddEventWatch: %s\n", SDL_GetError());
    /* con el visor nadie más procesa el «FutureResize» que deja pendiente el ajuste 4:3 de ac::iniciar: el primero, a mano */
    if (o->visor) g.redimensionar = 1;
    if (o->capturas) g.cap.describir(); /* RKO (06/11/26 21:11) — T7.18 (A) */
    gxtrad_iniciar(&g.tr, ac::sumidero, nullptr);
    if (!ac::hash_flujo_abrir("scon4: ventana")) return -1; /* RKO (27/11/26 16:46) — T9.8 (B): SCON4_GXTRAD_HASH (aurora_comun.hpp) */
    { /* RKO (11/11/26 19:55) — T7.21a (B): la capa de interfaz (sobre.h); sus variables ya las validó ventana.c (iz_leer_entorno) */
        const IzOpciones io{o->oculta, o->vivo};
        int activa = 0;
        if (iz_iniciar(&io, &activa) != 0) return -1;
        g.sobre = activa != 0;
        if (g.sobre && o->capturas && iz_sobre_capturas()) g.cap.llegada = captura_llegada;
    }
    if (const char* x = std::getenv("SCON4_VENTANA_ESTADO_PRUEBA"); x && *x) { /* RKO (07/11/26 08:20) — T7.19 (B) */
        long long n = -1, k = 0, p = -1;
        const int c = std::sscanf(x, "%lld:%lld:%lld", &n, &k, &p);
        if (c < 2 || n < 0 || k < 0 || (c == 3 && (p < 0 || p >= n))) {
            std::fprintf(stderr, "scon4: ventana: SCON4_VENTANA_ESTADO_PRUEBA=%s: N:K[:P] (copias; P < N)\n", x);
            return -1;
        }
        g.ep.activa = true, g.ep.n = n, g.ep.k = k, g.ep.p = c == 3 ? p : -1;
        std::fprintf(stderr, "scon4: ventana: prueba del estado de GX: guardar en la copia %lld, traductor nuevo%s, %lld copias en modo "
                             "análisis y reemisión al terminar la %lld\n", n, c == 3 ? (", aurora con el estado viejo de la copia " +
                             std::to_string(p)).c_str() : "", k, n + k);
    }
    g.m.reserve(1u << 16);
    /* RKO (11/11/26 14:00) — T7.20 (A): con el limitador, el margen de la espera activa (SCON4_VENTANA_ESPERA; aurora_comun.cpp) */
    char espera[64] = "";
    if (g.op.ritmo) std::snprintf(espera, sizeof espera, " (espera activa %lld µs)", (long long)(ac::espera_margen_ns() / 1000));
    std::fprintf(stderr, "scon4: ventana: %s, limitador %s%s, escala %g%s%s%s\n", o->oculta ? "oculta" : "visible",
                 g.op.ritmo ? "a 59,94 Hz por el retrace virtual" : "apagado", espera, escala, o->asincrono ? ", dibujos asíncronos" : "",
                 o->visor ? ", eventos compartidos con el visor" : "", o->capturas ? ", con capturas" : "");
    if (o->vsync) /* RKO (11/11/26 14:16) — T7.20 (B) */
        std::fprintf(stderr, "scon4: ventana: vsync (FIFO de aurora) con el limitador atado al monitor (%s)%s\n",
                     vb_fuente() == VB_DRM ? "vblank por DRM" : "ranuras del reloj", g.op.ritmo ? "" : "; SIN limitador: el FIFO marca el ritmo");
    g.listo = true;
    return 0;
}

extern "C" void va_frame(void* arg) {
    VaFrame* f = static_cast<VaFrame*>(arg);
    if (!g.listo) return;
    Muestra s;
    s.llegada = ac::reloj_ns();
    s.n = f->n, s.copia = f->copia, s.retrace = f->retrace, s.logico = f->logico, s.escena = f->escena, s.bytes = f->len;
    s.juego_us = g.fin_ant ? (uint32_t)((s.llegada - g.fin_ant) / 1000) : 0;

    eventos();
    if (g.cerrar) {
        s.res = R_CERRAR, s.desp = s.fin = ac::reloj_ns();
        g.m.push_back(s);
        f->cerrar = 1;
        return;
    }
    const float k_ancho = ajustar_formato(); /* RKO (13/11/26 07:39) — T7.22b (A): fuera del frame de aurora */
    const bool ok = empezar(s.res);
    const int64_t t0 = ac::reloj_ns();
    if (g.ancho_visto) { /* RKO (13/11/26 07:39) — T7.22b (A) */
        gxtrad_ancho(&g.tr, g.ancho ? 1 : 0, k_ancho);
        gxtrad_marcador(&g.tr, eo_opciones()->marcador == 1); /* RKO (13/11/26 20:50) — T7.24a (A): el marcador estirado (entreno.h), como el formato: desde este frame */
        if (g.ancho) g.frames_ancho++;
    }
    if (!ok) {
        g.tr.sumidero = descartar; /* el registro de gxdec sigue al día; aurora lo recibe entero en el frame siguiente */
    } else {
        if (g.resinc) gxtrad_restaurar(&g.tr, &g.tr.es.dec.r), g.resinc = false;
        if (!g.op.asincrono && !g.bloqueo) { /* ningún dibujo se salta mientras compila su pipeline (como dffview y hsdview) */
            ac::aurora_sub(AURORA_DIBUJOS_BLOQUEANTES);
            aurora::gx::fifo::write_u8(1);
            g.bloqueo = true;
        }
        if (g.op.antiparpadeo && !g.filtro) { /* RKO (06/11/26 16:54) — T7.17 (B): estado de aurora, persiste entre frames */
            ac::filtro_copias(true);
            g.filtro = true;
        }
    }
    const uint32_t ord0 = g.tr.es.dec.n_ordenes, dib0 = g.tr.es.dec.n_dibujos;
    int rc = GXDEC_OK;
    if (f->len && ep_analizar(f->copia)) { /* RKO (07/11/26 08:20) — T7.19 (B): SCON4_VENTANA_ESTADO_PRUEBA, modo análisis */
        const int64_t ta = ac::reloj_ns();
        rc = gxtrad_analizar(&g.tr, f->fifo, f->len, &f->mem);
        g.ep.ns_analizar += ac::reloj_ns() - ta, g.ep.analizados++;
    } else if (f->len) {
        rc = gxtrad_frame(&g.tr, f->fifo, f->len, &f->mem);
    }
    if (!ok) g.tr.sumidero = ac::sumidero, g.resinc = true;
    ep_despues(f, ok); /* RKO (07/11/26 08:20) — T7.19 (B) */
    ac::hash_flujo_frame(f->copia, f->n); /* RKO (27/11/26 16:46) — T9.8 (B): SCON4_GXTRAD_HASH, lo traducido de esta copia (y su reemisión) */
    s.rc = (int8_t)rc;
    if (rc != GXDEC_OK) {
        if (g.frames_error++ == 0) g.err_copia = f->copia, g.err_rc = rc, g.err_pos = g.tr.es.dec.err_pos;
        if (g.frames_error <= 5)
            std::fprintf(stderr, "scon4: ventana: copia %lld: gxdec %d (%s) en +%u\n", (long long)f->copia, rc, nombre_rc(rc),
                         g.tr.es.dec.err_pos);
    }
    g.ordenes += g.tr.es.dec.n_ordenes - ord0, g.dibujos += g.tr.es.dec.n_dibujos - dib0, g.bytes += f->len;
    if (f->len) sumar(g.st, g.tr.st);
    if (f->len && g.tr.st.ancho_uv_no) { /* RKO (13/11/26 07:58) — T7.22b (A) */
        if (g.ancho_uvno_copia < 0) g.ancho_uvno_copia = f->copia;
        g.ancho_uvno_ult = f->copia;
    }
    if (f->len && g.tr.st.ancho_imagen && g.ancho_imagen_copia < 0) g.ancho_imagen_copia = f->copia; /* RKO (13/11/26 07:57) — T7.22b (A) */
    if (ok && g.op.antiparpadeo) ac::presentar_copia(); /* RKO (06/11/26 16:54) — T7.17 (B): lo que se ve, con el filtro */
    /* RKO (11/11/26 19:55) — T7.21a (B): la capa de interfaz: los dibujos de ImGui de este frame (no tocan el EFB) y, con fuente «vivo», la
     * copia de pantalla que una pausa volvería a presentar (con el antiparpadeo vale la de presentar_copia) */
    int64_t ns_sobre = 0;
    if (ok && g.sobre) {
        const int64_t ts = ac::reloj_ns();
        iz_frame(&g.tr, &f->mem, f->logico, f->escena, s.res == R_PRESENTADO);
        if (iz_pausa_imagen()) {
            if (!g.op.antiparpadeo) ac::guardar_copia();
            /* RKO (13/11/26 07:39) — T7.22b (A): a 16:9, la copia de la pausa que leen las pruebas, a 853×480 */
            if (g.ancho && g.op.capturas && iz_sobre_capturas()) ac::guardar_copia_lectura();
            g.hay_guardada = true;
        }
        g.ult_copia = f->copia, g.ult_n = f->n;
        ns_sobre = ac::reloj_ns() - ts;
        s.sobre_us = (uint32_t)(ns_sobre / 1000);
    }
    const bool capturada = ok && g.op.capturas && f->copia >= 0 && (uint64_t)f->copia < g.lote.size() && g.lote[(size_t)f->copia];
    if (capturada) g.cap.pedir((uint32_t)f->copia, f->n);
    const int64_t t1 = ac::reloj_ns();
    limitar(f->retrace, s);
    s.desp = ac::reloj_ns();
    if (ok) aurora_end_frame(); /* drain: el hilo de la FIFO de aurora ha leído la RAM antes de volver al juego */
    s.fin = ac::reloj_ns();
    /* RKO (11/11/26 19:55) — T7.21a (B): SCON4_VENTANA_SOBRE_CAPTURAS: lo dibujado (ImGui::Render ya hecho por aurora_end_frame) se guarda
     * hasta que lleguen los píxeles de esta captura (captura_llegada) */
    if (capturada && g.sobre && g.cap.modo.canonica && iz_sobre_capturas()) iz_guardar_dibujos((uint32_t)f->copia, 0);
    g.cap.sondear(false);
    s.trad_us = (uint32_t)((t1 - t0 - ns_sobre) / 1000);
    s.aurora_us = (uint32_t)(((t0 - s.llegada) + (s.fin - s.desp)) / 1000);
    s.espera_us = (uint32_t)((s.desp - t1) / 1000); /* RKO (11/11/26 14:00) — T7.20 (A) */
    const int64_t cpu = ac::cpu_hilo_ns();
    s.cpu_us = g.fin_ant ? (uint32_t)((cpu - g.cpu_ant) / 1000) : 0;
    g.cpu_ant = cpu;
    g.fin_ant = s.fin;
    g.m.push_back(s);
    if (g.cerrar) f->cerrar = 1; /* llegó durante la espera: este frame ya está presentado */
}

extern "C" void va_terminar(void*) {
    if (!g.listo) return;
    g.listo = false;
    /* capturas que faltan: frames vacíos hasta que lleguen (como mucho 2 s), como dffview y hsdview */
    for (int i = 0; i < 120 && !g.cap.pendientes.empty(); i++) {
        uint8_t res;
        SDL_PumpEvents();
        if (empezar(res)) aurora_end_frame();
        g.cap.sondear(false);
        ac::dormir_ms(16);
    }
    g.cap.sondear(true);
    informe();
    if (g.sobre) iz_terminar(); /* RKO (11/11/26 19:55) — T7.21a (B): antes de cerrar aurora (y su ImGui) */
    SDL_RemoveEventWatch(vigilante, nullptr);
    if (raton::capa != aurora::input::kInvalidLayerId) { /* RKO (24/11/26 19:25) — T8.27 (C) */
        aurora::input::unregister_layer(raton::capa);
        raton::capa = aurora::input::kInvalidLayerId;
    }
    aurora_shutdown();
    gxtrad_cerrar(&g.tr);
    ac::hash_flujo_cerrar(); /* RKO (27/11/26 16:46) — T9.8 (B) */
}

/* ------------------------------------------------------------------ RKO (11/11/26 19:55) — T7.21a (B): la capa de interfaz ---- */
extern "C" int va_sobre(void) { return g.listo && g.sobre ? 1 : 0; }

/* Un frame de pausa (ventana_aurora.h). No hay FIFO del juego: aurora empieza un frame (que borra el EFB, como todos), recibe
 * solo «presenta la copia guardada» y los dibujos de ImGui, y lo termina. El registro de gxtrad no se toca: el frame siguiente
 * del juego se traduce igual que si no hubiera habido pausa, y aurora vuelve a borrar el EFB al empezarlo. Sin copia guardada
 * (pausa antes de la primera imagen), no presenta nada. */
extern "C" int va_pausa(void) {
    if (!g.listo || !g.sobre) return 0;
    const int64_t t0 = ac::reloj_ns();
    eventos();
    if (g.cerrar) return 1;
    if (!g.hay_guardada) return 0;
    /* RKO (13/11/26 09:20) — T7.22b (R): si aurora ha rehecho el EFB a 4:3 en la pausa (cambio de tamaño, F11), otra vez al formato de la imagen parada
     * (no al elegido en el menú, que se aplica al seguir): sin esto la copia guardada, ancha, se presenta apretada en 4:3 hasta seguir */
    if (g.ancho_visto) ajustar_formato(g.ancho ? 1 : 0);
    uint8_t res = 0;
    if (!empezar(res)) return 0;
    const int64_t t1 = ac::reloj_ns();
    ac::presentar_guardada(g.op.antiparpadeo != 0);
    iz_pausa_dibujar();
    /* pruebas (oculta, SCON4_VENTANA_SOBRE_CAPTURAS): la copia guardada, leída una vez por imagen parada */
    /* RKO (12/11/26 18:48) — T7.21b (A): y otra vez la misma imagen parada si el menú de entrenamiento ha cambiado (una composición por paso) */
    const bool otra = iz_pausa_releer() != 0;
    const bool leer = g.op.capturas && g.cap.modo.canonica && iz_sobre_capturas() && g.ult_copia >= 0 && (g.pausa_leida != g.ult_copia || otra);
    if (leer) g.cap.pedir_guardada((uint32_t)g.ult_copia, g.ult_n, g.op.antiparpadeo != 0);
    const int64_t t2 = ac::reloj_ns();
    aurora_end_frame();
    g.ns_pausa_empezar += t1 - t0, g.ns_pausa_terminar += ac::reloj_ns() - t2;
    if (leer) {
        iz_guardar_dibujos((uint32_t)g.ult_copia, 1);
        g.pausa_leida = g.ult_copia;
    }
    g.cap.sondear(false);
    g.pausas++;
    g.ns_pausas += ac::reloj_ns() - t0;
    return g.cerrar ? 1 : 0;
}

/* RKO (12/12/26 12:49) — T10.10: las pantallas de la red (ventana_aurora.h). Como va_pausa, sin el limitador ni el TSV; antes del primer frame del
 * juego no hay copia guardada y aurora presenta el EFB borrado. */
extern "C" int va_espera(void (*dibujar)(void*), void* ctx) {
    if (!g.listo) return 0;
    eventos();
    if (g.cerrar) return 1;
    uint8_t res = 0;
    if (!empezar(res)) return 0;
    if (g.hay_guardada) ac::presentar_guardada(g.op.antiparpadeo != 0);
    if (dibujar != nullptr && ImGui::GetCurrentContext() != nullptr) dibujar(ctx);
    aurora_end_frame();
    g.cap.sondear(false);
    return g.cerrar ? 1 : 0;
}

/* El atajo «pantalla» (F11). Solo con la ventana visible; aurora rehace la cadena de intercambio con el evento de tamaño. */
extern "C" void va_pantalla_completa(void) {
    if (!g.listo || g.op.oculta) return;
    SDL_Window* w = aurora_get_window();
    if (w == nullptr) return;
    const bool completa = (SDL_GetWindowFlags(w) & SDL_WINDOW_FULLSCREEN) != 0;
    if (!SDL_SetWindowFullscreen(w, !completa))
        std::fprintf(stderr, "scon4: ventana: pantalla completa: %s\n", SDL_GetError());
    else
        std::fprintf(stderr, "scon4: ventana: %s\n", completa ? "en ventana" : "a pantalla completa");
}
