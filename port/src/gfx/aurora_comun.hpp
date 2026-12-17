/* RKO (05/11/26 14:36) — T7.13 (B): lo común de las herramientas con aurora del preset con ventana (dffview, T7.6/T7.10, y
 * hsdview, T7.13), sacado de dffview.cpp sin cambiar su comportamiento: el registro de aurora, el arranque con la carpeta de
 * datos dentro de build/ y el modo sin ventana visible (--oculta), el frame empezado a mano, las capturas del EFB por readback
 * (PNG), la lista de --lote y el reloj con el limitador de 59,94 Hz. El porqué de cada pieza está en aurora_comun.cpp.
 *
 * Usa cabeceras internas de aurora 8e356df (lib/: gx/fifo.hpp, gfx/readback, window.hpp, webgpu/gpu.hpp, imgui.hpp): revisarlo
 * al cambiar el SHA de aurora (docs/f7/ventana.md §5). Solo Linux por ahora (clock_nanosleep, prctl, setenv, dlsym RTLD_NEXT),
 * como ventana.c: es del lado del host y de herramientas de escritorio (ADR 005). */
#ifndef SCON4_GFX_AURORA_COMUN_HPP
#define SCON4_GFX_AURORA_COMUN_HPP

#include <aurora/aurora.h>
#include <aurora/event.h>

#include "gfx/readback/readback.hpp" /* interna de aurora: StreamHandle */

#include <cstdint>
#include <map>
#include <string>
#include <vector>

namespace ac {

/* ---- registro de aurora: cuenta por nivel y mensajes distintos (los 200 primeros y todos los errores, a stderr) ---- */
struct Avisos {
    uint32_t n[5] = {};
    std::map<std::string, uint32_t> distintos; /* «nivel módulo: mensaje» → veces */
    uint32_t impresos = 0;
};
extern Avisos g_avisos;
void registro(AuroraLogLevel nivel, const char* modulo, const char* msg, unsigned int len);
/* «  aurora: N info, N avisos, N errores, N fatales» y una línea por aviso o error distinto (stdout) */
void imprimir_avisos();

/* ---- arranque ---- */
struct Arranque {
    const char* prog = "";             /* prefijo de los mensajes («dffview») */
    const char* app = "";              /* appName de aurora (título de la ventana) */
    const char* datos = nullptr;       /* --datos; nullptr = <carpeta del ejecutable>/<datos_defecto> */
    const char* datos_defecto = "";    /* «dffview-datos» */
    bool oculta = false;               /* --oculta */
    float escala = 0.f;                /* --escala K (> 0: EFB de K × 640×480; 0: el de la ventana) */
    bool volcar_texturas = false;      /* allowTextureDumps */
    /* RKO (11/11/26 14:16) — T7.20 (B): vsync de aurora (FIFO; FifoRelaxed si la superficie lo tiene). false = Mailbox, lo de
     * siempre; true solo con el monitor a 59,94 Hz (SCON4_VENTANA_MONITOR, ventana.c) y el limitador atado al vblank (vblank.c) */
    bool vsync = false;
    /* RKO (13/11/26 07:38) — T7.22b (A): aspecto del EFB FÍSICO (0 = el de aurora: el 4:3 del VI, lo de siempre; 16/9 = la imagen panorámica,
     * efb_ancho). El EFB lógico sigue en 640×480 */
    float aspecto = 0.f;
};
/* Carpeta de datos de aurora (user, cache y las cachés de Mesa: MESA_SHADER_CACHE_DIR y XDG_CACHE_HOME, nunca ~/.cache ni
 * ~/.local/share), holgura del temporizador a 1 µs, aurora_initialize (sin vsync, 1280×960, sin MEM1: la RAM es del llamador;
 * RKO 11/11/26 14:16 — T7.20, B: con vsync si a.vsync),
 * ajuste 4:3, escala fija y, con oculta, la ventana sin mostrar y sin superficie. Devuelve false con el mensaje en stderr. */
bool iniciar(const Arranque& a, AuroraInfo* info = nullptr, std::string* datos_usada = nullptr);

/* ---- RKO (13/11/26 07:38) — T7.22b (A): el EFB físico de la imagen panorámica (gxtrad_ancho; el porqué en aurora_comun.cpp, «16:9») ---- */
constexpr float ASPECTO_169 = 16.f / 9.f;
constexpr uint32_t CAP_ANCHO_169 = 853; /* la captura canónica en 16:9: round(480·16/9), el EFB físico a escala 1 */
/* el tamaño del EFB físico: aspecto ≤ 0 → el de aurora (get_window_size: 4:3 ajustado a la ventana); si no, escala K > 0 → alto
 * round(480·K) y ancho round(alto·aspecto); escala 0 → los píxeles de la ventana ajustados a ese aspecto */
void tam_efb(float aspecto, float escala, uint32_t& ancho, uint32_t& alto);
/* el tamaño del EFB físico en uso (webgpu::g_frameBuffer) */
void efb_actual(uint32_t& ancho, uint32_t& alto);
/* rehace el EFB físico a ancho×alto FUERA de un frame (con la ventana visible, con su superficie; con la oculta, crea la superficie un
 * momento, como ac::iniciar, y la suelta). false si aurora no lo ha dejado así (sin superficie: minimizada) */
bool poner_efb(uint32_t ancho, uint32_t alto, bool oculta);
/* el ancho de la captura canónica y de la lectura de la pausa: CAP_ANCHO (4:3) o CAP_ANCHO_169 (16:9); el alto, siempre 480 */
void ancho_captura(uint32_t ancho);
uint32_t ancho_captura();

/* ---- frame ---- */
/* aurora_update, o con la ventana oculta solo bombear SDL (aurora_update se quedaría en SDL_WaitEvent): nullptr = sin eventos */
const AuroraEvent* actualizar(bool oculta);
/* aurora_begin_frame, o sin superficie (oculta): el frame de ImGui, el de gfx y la FIFO, a mano.
 * RKO (11/11/26 19:48) — T7.21a (B): `imgui`, con la oculta, es el tamaño de ventana que se le da a ImGui en vez del de la ventana de SDL
 * (SCON4_VENTANA_SOBRE_TAM: sobre.h); nullptr = el de la ventana, lo de siempre */
bool empezar_frame(bool oculta, const AuroraWindowSize* imgui = nullptr);

/* ---- salida a la FIFO de aurora ---- */
void sumidero(void*, const void* datos, uint32_t len); /* GxSumidero de gxtrad → aurora::gx::fifo::write_data */
void aurora_sub(uint16_t sub);                          /* 0x50 + subórden de aurora (GX_AURORA_*) */
/* RKO (27/11/26 16:45) — T9.8 (B): SCON4_GXTRAD_HASH=RUTA (la red de T9.8: el flujo de gxtrad a aurora antes y después de un cambio). Con ella,
 * sumidero hashea (FNV-1a de 64 bits) lo que pasa y hash_flujo_frame escribe una línea por frame (copia, n, bytes, hash) y vuelve a
 * empezar; «{fifo}» en RUTA se cambia por SCON4_GXFIFO_LOG. Sin ella, nada (abrir devuelve true; frame y cerrar no hacen nada).
 * abrir: false si no se puede (con el mensaje). */
bool hash_flujo_abrir(const char* prog);
void hash_flujo_frame(long long copia, long long n);
void hash_flujo_cerrar();

/* ---- --lote: «0,15,30,45» o «0-59/5» → marca[f] = 1 (f < n_frames), último; false si está mal escrito o se sale ---- */
bool expandir_lote(const char* s, uint32_t n_frames, std::vector<uint8_t>& marca, uint32_t& ultimo);

/* ---- capturas del EFB (640×480 RGBA8 por readback) ---- */
constexpr uint32_t CAP_ANCHO = 640, CAP_ALTO = 480; /* el EFB lógico de aurora (vi::configured_fb_size sin VIConfigure) */
/* RKO (06/11/26 21:11) — T7.18 (A): la captura canónica y la nativa (el porqué, en aurora_comun.cpp, «capturas»).
 *  - canónica: 640×480 (el EFB lógico = la copia al XFB del juego, ya en 480 líneas). A escala 1 es la copia del EFB tal cual. A
 *    escala K ≠ 1 se reduce con Reduccion::CAJA (por defecto): la media de la huella K×K de cada píxel lógico, la misma copia del EFB
 *    con reducción de aurora que usan las copias a la mitad del juego (parches 0005/0006), truncada a 8 bits como Dolphin; o con
 *    Reduccion::PUNTO, la de T7.14-T7.17 (copia a K·640×K·480 y el píxel más cercano al centro de cada píxel lógico; se queda hasta
 *    que la puerta de imagen migre). A escala 1 las dos dan lo mismo bit a bit.
 *  - nativa: el EFB entero a la resolución interna (K·640×K·480 redondeado: get_render_target_size), sin reducir: lo que ve el
 *    usuario antes del ajuste a la ventana. Fichero <base>_fNNN_nativa.png. */
enum class Reduccion : uint8_t { CAJA = 0, PUNTO = 1 };
/* RKO (11/11/26 19:48) — T7.21a (B): PAUSA = la copia de pantalla guardada que la pausa del port vuelve a presentar (guardar_copia), leída
 * tal cual para las pruebas: <base>_fNNN_pausa.png (NNN = la copia que se quedó en pantalla); a escala 1 es la canónica bit a bit */
enum class TipoCaptura : uint8_t { CANONICA = 0, NATIVA = 1, PAUSA = 2 };
struct ModoCaptura {
    Reduccion reduccion = Reduccion::CAJA;
    bool canonica = true; /* <base>_fNNN.png */
    bool nativa = false;  /* <base>_fNNN_nativa.png */
};
const char* nombre_reduccion(Reduccion r);
bool leer_reduccion(const char* s, Reduccion& r);  /* «caja» | «punto»; false si no es ninguna */
bool leer_nativa(const char* s, ModoCaptura& m);   /* «0»/vacía = no; «1» = además; «solo» = solo la nativa; false si no vale */
/* SCON4_VENTANA_CAPTURA_REDUCCION y SCON4_VENTANA_CAPTURA_NATIVA (scon4-core); false con el mensaje en stderr si no valen */
bool modo_captura_entorno(const char* prog, ModoCaptura& m);
struct Captura {
    aurora::gfx::readback::StreamHandle flujo = 0;
    uint32_t frame = 0;      /* frame de la herramienta (del .dff, del juego…): va en el nombre */
    uint32_t presentado = 0; /* número de frame presentado en que se pidió */
    TipoCaptura tipo = TipoCaptura::CANONICA; /* RKO (06/11/26 21:11) — T7.18 (A) */
    uint32_t ancho = CAP_ANCHO, alto = CAP_ALTO; /* tamaño de la imagen pedida (la nativa, el del objetivo de render) */
};
/* al final del frame, antes de aurora_end_frame. RKO (06/11/26 21:11) — T7.18 (A): con el tipo y la reducción; la forma de antes
 * (sin argumentos) es la canónica con la reducción por defecto */
bool pedir_captura(Captura& c, TipoCaptura tipo = TipoCaptura::CANONICA, Reduccion red = Reduccion::CAJA);

/* ---- RKO (06/11/26 16:54) — T7.17 (B): el filtro antiparpadeo de las copias (parche de aurora 0007) ---- */
constexpr uint16_t AURORA_FILTRO_COPIAS = 0x0043;   /* GX_AURORA_SET_COPY_FILTER: u8; persiste en el estado de aurora */
constexpr uint16_t AURORA_PRESENTAR_COPIA = 0x0044; /* GX_AURORA_PRESENT_COPY: u64, la clave de una copia; solo este frame */
void filtro_copias(bool si); /* el filtro vertical de BP 0x53/0x54 en todas las copias del EFB (las del juego y las capturas) */
/* al final del frame (antes de las capturas y de aurora_end_frame): la copia de pantalla, una copia del EFB a RGBA8 de
 * 640×480 lógicos sin borrar (con el filtro, si está puesto), y que aurora presente esa copia en vez del EFB */
void presentar_copia();
/* RKO (11/11/26 19:48) — T7.21a (B): la pausa con imagen (interfaz.cpp, ventana_aurora.cpp: va_pausa). guardar_copia: al final de cada frame,
 * la misma copia de pantalla que presentar_copia pero con su propia clave y SIN presentarla (el frame enseña el EFB, como siempre);
 * presentar_guardada: en un frame de pausa (sin dibujos del juego), que aurora presente la última copia guardada (con
 * `de_antiparpadeo`, la de presentar_copia, que ya se hace en cada frame con el filtro). Las copias viven en aurora entre frames
 * (g_gxState.copyTextures, por clave). */
void guardar_copia();
void presentar_guardada(bool de_antiparpadeo);
/* RKO (13/11/26 07:38) — T7.22b (A): con la captura a 16:9 (ancho_captura() ≠ 640), la lectura de la pausa para las pruebas sale de otra copia
 * guardada a ancho_captura()×480 (la de guardar_copia es de 640×480 LÓGICOS: presentada se ve bien a cualquier tamaño, pero leída
 * daría la imagen ancha apretada en 640). Solo con capturas (la llama ventana_aurora.cpp junto a guardar_copia) */
void guardar_copia_lectura();
bool escribir_png(const char* ruta, const uint8_t* gx); /* RGBA8 de GX (teselas de 4×4) → PNG RGB, 640×480 */
/* RKO (06/11/26 21:11) — T7.18 (A): de cualquier tamaño (teselas de 4×4 completas: ancho y alto redondeados a 4 en el búfer) */
bool escribir_png(const char* ruta, const uint8_t* gx, uint32_t ancho, uint32_t alto);
struct Capturas {
    const char* prog = "";
    const char* dir = nullptr;  /* --capturas */
    std::string base;           /* <dir>/<base>_fNNN.png (y <base>_fNNN_nativa.png) */
    ModoCaptura modo{};         /* RKO (06/11/26 21:11) — T7.18 (A): qué se pide en cada frame del lote y cómo se reduce */
    std::vector<Captura> pendientes;
    uint32_t ok = 0, mal = 0;
    void pedir(uint32_t frame, uint32_t presentado);   /* pedir_captura (las de modo) y a la cola (o cuenta mal y avisa) */
    /* RKO (11/11/26 19:48) — T7.21a (B): `llegada` (opcional; nullptr = lo de siempre): al llegar los píxeles de una captura canónica o de
     * pausa, además de escribir su PNG, se llama con ellos (RGBA8 de GX en teselas de 4×4, solo durante la llamada): la capa de
     * interfaz compone con ellos el _sobre.png (SCON4_VENTANA_SOBRE_CAPTURAS). pedir_guardada: la lectura de la copia guardada
     * de la pausa (TipoCaptura::PAUSA), sin copia nueva: para las pruebas con la oculta. */
    void (*llegada)(const Captura& c, const uint8_t* gx) = nullptr;
    void pedir_guardada(uint32_t frame, uint32_t presentado, bool de_antiparpadeo);
    void describir() const;                            /* una línea a stderr: tipos y reducción (con la escala de aurora) */
    void sondear(bool forzar_fin);                     /* escribe las que han llegado; con forzar_fin, da las demás por perdidas */
};

/* ---- reloj y limitador de 59,94 Hz (ventana.c): frame n en ancla + n · 1001/60000 s, reanclando a más de 2 periodos ---- */
constexpr int64_t PERIODO_NS = 16683333LL; /* 1001/60000 s; la fracción va en limite_ns */
int64_t reloj_ns();
int64_t limite_ns(uint64_t n);
void dormir_hasta(int64_t t);
void dormir_ms(int ms);
/* RKO (11/11/26 14:00) — T7.20 (A): la espera híbrida del limitador (el porqué y las medidas, en aurora_comun.cpp, «reloj»):
 * duerme hasta t − margen y hace espera activa (pausa de CPU) el último tramo. Margen = SCON4_VENTANA_ESPERA (µs; 0 = solo
 * dormir, como hasta T7.19), leída en iniciar; sin la variable, ESPERA_DEFECTO_US. */
constexpr int64_t ESPERA_DEFECTO_US = 500;
bool leer_espera(const char* prog);  /* SCON4_VENTANA_ESPERA → el margen; false (con el mensaje en stderr) si no vale */
int64_t espera_margen_ns();          /* el margen en uso */
int64_t esperar_preciso(int64_t t);  /* hasta t (CLOCK_MONOTONIC, ns) con el margen; devuelve los ns de espera activa */
int64_t cpu_hilo_ns();               /* tiempo de CPU del hilo que llama (CLOCK_THREAD_CPUTIME_ID) */
struct Limitador {
    int64_t ancla = 0;
    uint64_t n = 0;
    void reanclar() { ancla = 0; }
    void esperar(); /* tras presentar: espera (esperar_preciso) hasta el instante del frame siguiente */
};

} // namespace ac

#endif
