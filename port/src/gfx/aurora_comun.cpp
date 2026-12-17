/* RKO (05/11/26 14:36) — T7.13 (B): lo común de dffview y hsdview (aurora_comun.hpp). Sale de dffview.cpp (T7.6 y T7.10 B) tal
 * cual: mismos mensajes (con el nombre de la herramienta delante), mismas capturas y mismo orden de llamadas a aurora; dffview
 * da la misma captura antes y después (build/t713/b/base). */
#include "aurora_comun.hpp"

#include <aurora/gfx.h>

#include "gfx/frame.hpp"  /* gfx::begin_frame (--oculta) */
#include "gfx/recording.hpp" /* get_render_target_size (captura nativa; RKO 06/11/26 21:11 — T7.18, A) */
#include "gx/fifo.hpp"    /* la FIFO que lee su procesador de órdenes */
#include "gx/readback.hpp" /* capture_copies */
#include "imgui.hpp"      /* imgui::new_frame (--oculta) */
#include "webgpu/gpu.hpp" /* release_surface (--oculta) */
#include "window.hpp"     /* set_frame_buffer_aspect_fit, set_frame_buffer_scale, resize_swapchain */

#include "gxtrad.h" /* GXTRAD_OP_AURORA y las subórdenes de copia */

#include <SDL3/SDL_events.h>
#include <SDL3/SDL_filesystem.h>
#include <SDL3/SDL_video.h>
#if !defined(_WIN32)
#include <dlfcn.h>
#endif
#include <png.h>

#include <algorithm>
#include <cmath> /* std::lround (RKO 13/11/26 07:38 — T7.22b, A) */
#include <cerrno>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <ctime>
#if defined(__linux__)
#include <sys/prctl.h>
#endif
#if defined(__x86_64__) || defined(__i386__) || defined(_M_X64) || defined(_M_IX86)
#include <immintrin.h> /* _mm_pause (espera activa del limitador; RKO 11/11/26 14:00 — T7.20, A) */
#endif

/* RKO (24/10/26 19:22) — T7.10 (B): --oculta. aurora crea la ventana con SDL_WINDOW_HIDDEN y la muestra al final de
 * aurora_initialize (window::show_window); no hay opción para que no lo haga. aurora va enlazada en estático en el
 * ejecutable y SDL3 es una biblioteca compartida, así que esta definición tapa la de SDL para las llamadas de aurora: con
 * --oculta no muestra nada, y sin ella llama a la de SDL (dlsym RTLD_NEXT). Solo las herramientas (dffview, hsdview); el port
 * no lo hace. Este fichero se compila dentro de cada ejecutable (no en una biblioteca): la definición tiene que enlazarse siempre.
 * RKO (05/11/26 19:53) — T7.14 (R): desde T7.14 también scon4-core --ventana (SCON4_VENTANA_OCULTA=1), y ahí va en la biblioteca
 * scon4_ventana: entra porque ventana_aurora.o pide ac::iniciar, que está en este mismo objeto (port/src/gfx/CMakeLists.txt). OJO:
 * la ventana del visor 2D (--visor, visor2d.c) no pasa por aquí (SDL_CreateWindow sin SDL_WINDOW_HIDDEN): con la oculta y
 * --visor (o SCON4_VISOR_CAPTURAS, que también lo abre), la ventana del visor SÍ se ve. */
static bool g_sin_mostrar = false;
#if !defined(_WIN32)
extern "C" bool SDL_ShowWindow(SDL_Window* w) {
    if (g_sin_mostrar) return true;
    using Fn = bool (*)(SDL_Window*);
    static Fn real = reinterpret_cast<Fn>(dlsym(RTLD_NEXT, "SDL_ShowWindow"));
    return real != nullptr && real(w);
}
#endif
/* RKO (11/12/26 21:56) — T10.5 (F10): en Windows SDL3 es una DLL y aurora la llama por su tabla de importación: una definición en el .exe no
 * tapa la de SDL (ni hay RTLD_NEXT). Con --oculta, la ventana se esconde justo después de aurora_initialize (abajo): puede verse un instante. */

namespace ac {

/* ------------------------------------------------------------------ registro de aurora ---- */
Avisos g_avisos;

namespace {
const char* const NIVELES[] = {"depuración", "info", "aviso", "error", "fatal"};

std::string unir(const std::string& a, const char* b) { return a.empty() || a.back() == '/' ? a + b : a + "/" + b; }

uint8_t g_destino_captura[32]; /* su dirección es la clave de la copia en aurora: no es de la RAM del llamador */
uint8_t g_destino_nativa[32];  /* RKO (06/11/26 21:11) — T7.18 (A): la nativa, otra copia (las dos pueden ir en el mismo frame) */
constexpr uint64_t CAP_CLAVE = 1;
constexpr uint32_t GX_TF_RGBA8_ = 6;
} // namespace

void registro(AuroraLogLevel nivel, const char* modulo, const char* msg, unsigned int len) {
    const unsigned l = (unsigned)nivel < 5 ? (unsigned)nivel : 4u;
    g_avisos.n[l]++;
    std::string clave = std::string(NIVELES[l]) + " " + (modulo ? modulo : "") + ": " + std::string(msg, len);
    uint32_t& veces = g_avisos.distintos[clave];
    if (veces++ == 0 && (g_avisos.impresos < 200 || l >= LOG_ERROR)) {
        g_avisos.impresos++;
        std::fprintf(stderr, "[aurora/%s] %s: %.*s\n", NIVELES[l], modulo ? modulo : "", (int)len, msg);
    }
    if (nivel == LOG_FATAL) std::fflush(stderr); /* aurora aborta después */
}

void imprimir_avisos() {
    std::printf("  aurora: %u info, %u avisos, %u errores, %u fatales\n", g_avisos.n[LOG_INFO], g_avisos.n[LOG_WARNING],
                g_avisos.n[LOG_ERROR], g_avisos.n[LOG_FATAL]);
    for (const auto& [msg, n] : g_avisos.distintos)
        if (msg.rfind("aviso", 0) == 0 || msg.rfind("error", 0) == 0) std::printf("    %u× %s\n", n, msg.c_str());
}

/* ------------------------------------------------------------------ arranque ---- */
bool iniciar(const Arranque& a, AuroraInfo* info_out, std::string* datos_usada) {
    g_sin_mostrar = a.oculta;
    /* carpeta de datos de aurora (y de Mesa) dentro de build/ o la que se pida; nunca ~/.local/share */
    std::string datos;
    if (a.datos) datos = a.datos;
    else {
        const char* exe = SDL_GetBasePath();
        if (!exe) {
            std::fprintf(stderr, "%s: sin carpeta del ejecutable (%s); usa --datos\n", a.prog, SDL_GetError());
            return false;
        }
        datos = unir(exe, a.datos_defecto);
    }
    const std::string user = unir(datos, "user"), cache = unir(datos, "cache"), mesa = unir(cache, "mesa_shader_cache"),
                      xdg = unir(cache, "xdg");
    if (!SDL_CreateDirectory(user.c_str()) || !SDL_CreateDirectory(cache.c_str()) || !SDL_CreateDirectory(xdg.c_str())) {
        std::fprintf(stderr, "%s: no puedo crear %s: %s\n", a.prog, datos.c_str(), SDL_GetError());
        return false;
    }
    setenv("MESA_SHADER_CACHE_DIR", mesa.c_str(), 1);
    setenv("XDG_CACHE_HOME", xdg.c_str(), 1);
#if defined(__linux__)
    prctl(PR_SET_TIMERSLACK, 1000UL);
#endif
    if (!leer_espera(a.prog)) return false; /* RKO (11/11/26 14:00) — T7.20 (A): SCON4_VENTANA_ESPERA (abajo, «reloj») */

    AuroraConfig cfg{};
    cfg.appName = a.app;
    cfg.userPath = user.c_str();
    cfg.cachePath = cache.c_str();
    /* RKO (07/11/26 08:07) — T7.19 (A): SCON4_AURORA_BACKEND=nulo elige el backend Null de Dawn (sin GPU: aurora traduce, valida y
     * «dibuja» sin hacer nada; las capturas salen vacías) para la variante «backend nulo» del lockstep L1 (docs/f7/verificacion.md
     * §4.1, tools/verify/lockstep.sh); vulkan lo fuerza; auto o sin la variable, lo de siempre (aurora elige; aquí, Vulkan). Si el
     * pedido no se puede abrir, aurora sigue con su orden de preferencia: el registro de aurora dice cuál ha usado. */
    /* RKO (11/12/26 22:24) — T10.6 (F10, decisión del usuario): en Windows, Vulkan por defecto (aurora elegiría D3D12). Con D3D12 el
     * origen del viewport en −1/12 de píxel del parche 0004 deja negras la última columna y fila del EFB; Vulkan da la imagen de Linux y el
     * paquete no necesita dxil.dll ni dxcompiler.dll (cerradas). Sin Vulkan, aurora sigue con su orden (D3D12). d3d12 lo fuerza. */
#if defined(_WIN32)
    cfg.desiredBackend = BACKEND_VULKAN;
#else
    cfg.desiredBackend = BACKEND_AUTO;
#endif
    if (const char* b = std::getenv("SCON4_AURORA_BACKEND"); b != nullptr && *b != '\0') {
        if (std::strcmp(b, "nulo") == 0 || std::strcmp(b, "null") == 0) cfg.desiredBackend = BACKEND_NULL;
        else if (std::strcmp(b, "vulkan") == 0) cfg.desiredBackend = BACKEND_VULKAN;
        else if (std::strcmp(b, "d3d12") == 0) cfg.desiredBackend = BACKEND_D3D12;
        else if (std::strcmp(b, "auto") == 0) cfg.desiredBackend = BACKEND_AUTO;
        else {
            std::fprintf(stderr, "%s: SCON4_AURORA_BACKEND=%s no vale (nulo | vulkan | d3d12 | auto)\n", a.prog, b);
            return false;
        }
    }
    /* RKO (11/11/26 14:16) — T7.20 (B): FIFO solo si se pide (scon4-core con el monitor a 59,94 Hz: ventana.c, vblank.c); dffview y
     * hsdview no lo piden: Mailbox, como siempre */
    cfg.vsync = a.vsync;
    cfg.pauseOnFocusLost = false;
    cfg.allowTextureDumps = a.volcar_texturas; /* DDS de cada textura que decodifica, en <datos>/cache/texture_dumps */
    cfg.windowPosX = -1;
    cfg.windowPosY = -1;
    cfg.windowWidth = 1280;
    cfg.windowHeight = 960;
    cfg.logCallback = registro;
    cfg.logLevel = LOG_INFO;
    cfg.mem1Size = 0; /* la RAM es la del llamador (la del visor en dffview, la de consola en hsdview) */
    cfg.mem2Size = 0;
    /* RKO (06/11/26 16:59) — T7.17: las copias del EFB que reducen (la copia de pantalla de 320×240 de fundidos y transiciones) van por
     * defecto a la resolución interna, como Dolphin con «Scaled EFB Copy» (lo eligió el usuario en la sesión: «se disimula mejor
     * el modelo pixelado»). SCON4_VENTANA_COPIAS=consola las deja a su tamaño lógico, como la consola a 1× (parches 0006/0007). A
     * escala 1 las dos dan lo mismo. aurora la lee una vez, en la primera copia: basta con fijarla antes de iniciar. */
    setenv("SCON4_VENTANA_COPIAS", "interna", 0);
    const AuroraInfo info = aurora_initialize(0, nullptr, &cfg);
    if (!info.window) {
        std::fprintf(stderr, "%s: aurora no ha abierto la ventana\n", a.prog);
        return false;
    }
#if defined(_WIN32)
    if (g_sin_mostrar) SDL_HideWindow(info.window); /* T10.5: ver SDL_ShowWindow, arriba */
#endif
    aurora::window::set_frame_buffer_aspect_fit(true);
    /* RKO (24/10/26 19:22) — T7.10 (B): resolución interna fija (--escala) y, con --oculta, el EFB se dimensiona ya (con la
     * superficie aún viva: webgpu::resize_swapchain no hace nada sin ella) y luego se suelta la superficie */
    if (a.escala > 0.f) aurora::window::set_frame_buffer_scale(a.escala);
    if (a.oculta) {
        const AuroraWindowSize ws = aurora::window::get_window_size();
        uint32_t w = ws.fb_width, h = ws.fb_height;
        if (a.aspecto > 0.f) tam_efb(a.aspecto, a.escala, w, h); /* RKO (13/11/26 07:38) — T7.22b (A): el EFB físico a 16:9 */
        aurora::webgpu::resize_swapchain(w, h, ws.native_fb_width, ws.native_fb_height, true);
        aurora::webgpu::release_surface();
        std::fprintf(stderr, "%s: sin ventana visible (--oculta): EFB de %u×%u\n", a.prog, w, h);
    }
    std::fprintf(stderr, "%s: ventana %s (backend %d, escala %g); datos de aurora en %s\n", a.prog,
                 a.oculta ? "creada sin mostrar" : "abierta", (int)info.backend, a.escala, datos.c_str());
    if (info_out) *info_out = info;
    if (datos_usada) *datos_usada = datos;
    return true;
}

/* ------------------------------------------------------------------ 16:9 ---- */
/* RKO (13/11/26 07:38) — T7.22b (A): el EFB físico de la imagen panorámica. aurora mapea el EFB lógico (vi::configured_fb_size, 640×480) al
 * físico con una escala X y otra Y (map_logical_viewport, map_logical_scissor, scale_copy_dst, map_logical_copy_rect), y presenta el
 * físico ajustado a la ventana con SU aspecto (webgpu::calculate_present_viewport). Con un físico de 16:9 la imagen del juego sale
 * estirada a lo ancho y gxtrad la compensa (gxtrad_ancho, «16:9» en gxtrad.c). El tamaño del físico lo decide aurora en
 * window::get_window_size (con el ajuste al aspecto del VI, 4:3) cada vez que rehace la cadena de intercambio; aquí se pone otro con
 * webgpu::resize_swapchain, como ya hacían ac::iniciar con la oculta y ventana_aurora.cpp con el visor: sin parche de aurora. Si aurora
 * lo rehace (al cambiar la ventana de tamaño, al refrescar la superficie), el host lo vuelve a poner en el frame siguiente
 * (ventana_aurora.cpp, ajustar_formato). */
namespace {
uint32_t g_cap_ancho = CAP_ANCHO;
uint8_t g_destino_lectura[32]; /* la copia de la pausa para leerla a 16:9 (guardar_copia_lectura) */
} // namespace

void tam_efb(float aspecto, float escala, uint32_t& ancho, uint32_t& alto) {
    const AuroraWindowSize ws = aurora::window::get_window_size();
    if (aspecto <= 0.f) {
        ancho = ws.fb_width, alto = ws.fb_height;
        return;
    }
    if (escala > 0.f) {
        alto = (uint32_t)std::max(1L, std::lround((float)CAP_ALTO * escala));
        ancho = (uint32_t)std::max(1L, std::lround((float)alto * aspecto));
        return;
    }
    const uint32_t w = std::max(1u, ws.native_fb_width), h = std::max(1u, ws.native_fb_height);
    if ((float)w / (float)h > aspecto) ancho = (uint32_t)std::max(1L, std::lround((float)h * aspecto)), alto = h;
    else ancho = w, alto = (uint32_t)std::max(1L, std::lround((float)w / aspecto));
}

void efb_actual(uint32_t& ancho, uint32_t& alto) {
    ancho = aurora::webgpu::g_frameBuffer.size.width, alto = aurora::webgpu::g_frameBuffer.size.height;
}

bool poner_efb(uint32_t ancho, uint32_t alto, bool oculta) {
    const AuroraWindowSize ws = aurora::window::get_window_size();
    if (oculta) { /* sin superficie no se rehace nada (resize_swapchain_internal): una, el momento justo, como en ac::iniciar */
        if (!aurora::webgpu::refresh_surface(true)) return false;
        aurora::webgpu::resize_swapchain(ancho, alto, ws.native_fb_width, ws.native_fb_height, true);
        aurora::webgpu::release_surface();
    } else {
        aurora::webgpu::resize_swapchain(ancho, alto, ws.native_fb_width, ws.native_fb_height);
    }
    uint32_t w = 0, h = 0;
    efb_actual(w, h);
    return w == ancho && h == alto;
}

void ancho_captura(uint32_t ancho) { g_cap_ancho = ancho ? ancho : CAP_ANCHO; }
uint32_t ancho_captura() { return g_cap_ancho; }

/* ------------------------------------------------------------------ frame ---- */
/* RKO (24/10/26 19:22) — T7.10 (B): aurora_begin_frame sin la superficie (--oculta). El de aurora devuelve false con la
 * ventana oculta (window::is_paused) y, sin superficie, la vuelve a crear; aquí se hace lo demás: el frame de ImGui (lo
 * congela aurora_end_frame), el paquete de frame de gfx y la FIFO. aurora_end_frame, sin superficie, dibuja, envía y llama
 * a los callbacks de lectura, pero no presenta («Skipping present; window not presentable», nivel info). */
/* RKO (24/10/26 19:31) — T7.10 (B): aurora_update con la ventana oculta se queda en SDL_WaitEvent (window::poll_events: con
 * window::is_paused, espera un evento que no llega nunca). Con --oculta solo se bombean los eventos de SDL (Wayland) y no
 * hay teclas. */
const AuroraEvent* actualizar(bool oculta) {
    if (!oculta) return aurora_update();
    SDL_PumpEvents();
    return nullptr;
}

bool empezar_frame(bool oculta, const AuroraWindowSize* imgui) {
    if (!oculta) return aurora_begin_frame();
    /* RKO (11/11/26 19:48) — T7.21a (B): con `imgui`, ese tamaño de ventana para ImGui (sobre.h: SCON4_VENTANA_SOBRE_TAM) */
    aurora::imgui::new_frame(imgui != nullptr ? *imgui : aurora::window::get_window_size());
    if (!aurora::gfx::begin_frame()) return false;
    aurora::gx::fifo::begin_frame();
    return true;
}

/* ------------------------------------------------------------------ salida a aurora ---- */
/* RKO (27/11/26 16:45) — T9.8 (B): SCON4_GXTRAD_HASH (aurora_comun.hpp, hash_flujo_*): el hash FNV-1a de 64 bits de lo que gxtrad manda a aurora por
 * este sumidero, por frame. Apagado (sin la variable) no hay fichero y el sumidero solo mira un puntero nulo: ni cuesta ni cambia nada. */
namespace {
std::FILE* g_hf = nullptr;
uint64_t g_hf_h = 0xcbf29ce484222325ull, g_hf_n = 0;
} // namespace

void sumidero(void*, const void* datos, uint32_t len) {
    if (g_hf != nullptr) [[unlikely]] { /* RKO (27/11/26 16:45) — T9.8 (B) */
        const uint8_t* p = static_cast<const uint8_t*>(datos);
        for (uint32_t i = 0; i < len; i++) g_hf_h = (g_hf_h ^ p[i]) * 0x100000001b3ull;
        g_hf_n += len;
    }
    aurora::gx::fifo::write_data(datos, len);
}

/* RKO (27/11/26 16:45) — T9.8 (B): «{fifo}» en la ruta = el valor de SCON4_GXFIFO_LOG (una ruta por ejecución en tools/verify/lockstep.sh) */
bool hash_flujo_abrir(const char* prog) {
    const char* v = std::getenv("SCON4_GXTRAD_HASH");
    if (v == nullptr || *v == '\0') return true;
    std::string ruta = v;
    if (const size_t i = ruta.find("{fifo}"); i != std::string::npos) {
        const char* f = std::getenv("SCON4_GXFIFO_LOG");
        if (f == nullptr || *f == '\0') {
            std::fprintf(stderr, "%s: SCON4_GXTRAD_HASH=%s pide {fifo} y no hay SCON4_GXFIFO_LOG\n", prog, v);
            return false;
        }
        ruta.replace(i, 6, f);
    }
    g_hf = std::fopen(ruta.c_str(), "w");
    if (g_hf == nullptr) {
        std::fprintf(stderr, "%s: SCON4_GXTRAD_HASH: no puedo escribir %s: %s\n", prog, ruta.c_str(), std::strerror(errno));
        return false;
    }
    std::fprintf(g_hf, "#copia\tn\tbytes\thash_flujo\n");
    std::fprintf(stderr, "%s: hash del flujo de gxtrad por frame en %s\n", prog, ruta.c_str());
    return true;
}

void hash_flujo_frame(long long copia, long long n) {
    if (g_hf == nullptr) return;
    std::fprintf(g_hf, "%lld\t%lld\t%llu\t%016llx\n", copia, n, (unsigned long long)g_hf_n, (unsigned long long)g_hf_h);
    std::fflush(g_hf);
    g_hf_h = 0xcbf29ce484222325ull, g_hf_n = 0;
}

void hash_flujo_cerrar() {
    if (g_hf != nullptr) std::fclose(g_hf);
    g_hf = nullptr;
}

void aurora_sub(uint16_t sub) {
    aurora::gx::fifo::write_u8(GXTRAD_OP_AURORA);
    aurora::gx::fifo::write_u16(sub);
}

/* ------------------------------------------------------------------ --lote ---- */
/* RKO (24/10/26 19:22) — T7.10 (B): «0,15,30,45» o «0-59/5» (como --shots de dolphin_nogui.sh, pero desde 0) → frames
 * ordenados y sin repetir; false si está mal escrito o se sale de n_frames */
bool expandir_lote(const char* s, uint32_t n_frames, std::vector<uint8_t>& marca, uint32_t& ultimo) {
    marca.assign(n_frames, 0);
    bool alguno = false;
    std::string t = s;
    size_t i = 0;
    while (i <= t.size()) {
        const size_t coma = std::min(t.find(',', i), t.size());
        const std::string item = t.substr(i, coma - i);
        i = coma + 1;
        if (item.empty()) continue;
        char* fin = nullptr;
        const long a = std::strtol(item.c_str(), &fin, 10);
        long b = a, paso = 1;
        if (*fin == '-') b = std::strtol(fin + 1, &fin, 10);
        if (*fin == '/') paso = std::strtol(fin + 1, &fin, 10);
        if (*fin != '\0' || a < 0 || b < a || paso < 1 || b >= (long)n_frames) return false;
        for (long f = a; f <= b; f += paso) {
            marca[(size_t)f] = 1;
            if (!alguno || (uint32_t)f > ultimo) ultimo = (uint32_t)f;
            alguno = true;
        }
    }
    return alguno;
}

/* ------------------------------------------------------------------ capturas ---- */
/* RKO (06/11/26 21:11) — T7.18 (A): la captura canónica (docs/f7/verificacion.md §2.4; T7.18, la puerta de imagen).
 *
 * Qué es. Lo que la consola manda a la tele es la copia al XFB: el juego (video.c, HSD_VICopyEFB2XFBPtr, modo 0) copia el EFB
 * desde 0, 0 con el ancho y el alto del EFB del modo de vídeo (GXSetDispCopySrc; 640×480) y la pinza arriba y abajo
 * (GXSetCopyClamp 3) a un XFB de 528 líneas (GXSetDispCopyYScale) que el VI vuelve a llevar a la pantalla; Dolphin vuelca ese frame a 640×480 (FrameDumpsResolutionType=2), así que se compara
 * la copia ya en 480 líneas: el EFB lógico. gxtrad no manda la copia al XFB a aurora (termina el frame), y aquí se inyecta una
 * igual al final del frame: rectángulo 0, 0, 640, 480, RGBA8, sin borrar y con la pinza (bits 0-1 del BP 0x52; solo cuenta con
 * el antiparpadeo, y entonces da lo mismo: el rectángulo es el EFB entero), y se lee con el readback de aurora (sin ImGui).
 *
 * La reducción desde la escala K (fijada en T7.18). Antes (T7.14-T7.17, Reduccion::PUNTO) la copia iba a un destino de 640×480
 * sin mipmap: aurora la hacía a K·640×K·480 (scale_copy_dst) y el empaquetado del readback (copy_pack.cpp, source_coord) tomaba el
 * texel más cercano al centro de cada píxel lógico: un remuestreo por punto, con dientes de sierra y moiré en lo fino, que dependía
 * de la fase de K (a 1,4708 salta 1 o 2 píxeles del host). Ahora (Reduccion::CAJA) el destino lleva el byte de mipmap (como
 * dffcopias --nativa de T7.17): con el 0006 aurora hace la copia a su tamaño lógico, 640×480, y la conversión (tex_copy_conv.cpp,
 * sample_efb) hace la media de la huella K×K de cada píxel lógico con n×n muestras bilineales, n = ⌈K⌉ (exacta a escala entera,
 * aproximada a K fraccionaria: 2×2 muestras a 1,4708) y la trunca a 8 bits como las copias de Dolphin (0005). Es la misma
 * reducción que usan las copias a la mitad del juego, sin código nuevo en aurora, y es lo que se ve a 1× con supermuestreo. La
 * opción «interna» de las copias (0007) no la toca: solo cambia las que reducen respecto al rectángulo (aquí, 640 → 640). A escala
 * 1 las dos reducciones son la misma copia (n = 1, el mismo tamaño): bit a bit lo de antes.
 *
 * La nativa: el mismo rectángulo a un destino del tamaño del objetivo de render, con mipmap (no lo escala; 1:1 con el
 * rectángulo de map_logical_copy_rect mientras K < 6: con K ≥ 6 el desplazamiento de 1/12 de píxel del 0004 quita una columna y
 * aurora remuestrea). */
const char* nombre_reduccion(Reduccion r) { return r == Reduccion::PUNTO ? "punto" : "caja"; }

bool leer_reduccion(const char* s, Reduccion& r) {
    if (std::strcmp(s, "caja") == 0) r = Reduccion::CAJA;
    else if (std::strcmp(s, "punto") == 0) r = Reduccion::PUNTO;
    else return false;
    return true;
}

bool leer_nativa(const char* s, ModoCaptura& m) {
    if (s == nullptr || *s == '\0' || std::strcmp(s, "0") == 0) m.canonica = true, m.nativa = false;
    else if (std::strcmp(s, "1") == 0) m.canonica = true, m.nativa = true;
    else if (std::strcmp(s, "solo") == 0) m.canonica = false, m.nativa = true;
    else return false;
    return true;
}

bool modo_captura_entorno(const char* prog, ModoCaptura& m) {
    const char* r = std::getenv("SCON4_VENTANA_CAPTURA_REDUCCION");
    if (r != nullptr && *r != '\0' && !leer_reduccion(r, m.reduccion)) {
        std::fprintf(stderr, "%s: SCON4_VENTANA_CAPTURA_REDUCCION=%s no vale (caja o punto)\n", prog, r);
        return false;
    }
    const char* n = std::getenv("SCON4_VENTANA_CAPTURA_NATIVA");
    if (!leer_nativa(n, m)) {
        std::fprintf(stderr, "%s: SCON4_VENTANA_CAPTURA_NATIVA=%s no vale (0, 1 o solo)\n", prog, n);
        return false;
    }
    return true;
}

bool pedir_captura(Captura& c, TipoCaptura tipo, Reduccion red) {
    uint32_t ancho = g_cap_ancho, alto = CAP_ALTO; /* RKO (13/11/26 07:38) — T7.22b (A): 853 con el 16:9 (el rectángulo sigue siendo 640×480 lógicos) */
    uint8_t mipmap = red == Reduccion::CAJA ? 1 : 0;
    const uint8_t* destino = g_destino_captura;
    if (tipo == TipoCaptura::NATIVA) {
        const auto [w, h] = aurora::gfx::get_render_target_size();
        ancho = w, alto = h, mipmap = 1, destino = g_destino_nativa;
    }
    c.tipo = tipo, c.ancho = ancho, c.alto = alto;
    c.flujo = aurora::gfx::readback::create_stream();
    /* copia del EFB a textura como la del juego (gxtrad: LOAD_COPY_SRC/DST/DEST y BP 0x52), sin borrar (bit 11 a 0) */
    aurora_sub(GXTRAD_LOAD_COPY_SRC);
    aurora::gx::fifo::write_u32(0);
    aurora::gx::fifo::write_u32(0);
    aurora::gx::fifo::write_u32(CAP_ANCHO);
    aurora::gx::fifo::write_u32(CAP_ALTO);
    aurora_sub(GXTRAD_LOAD_COPY_DST);
    aurora::gx::fifo::write_u32(ancho);
    aurora::gx::fifo::write_u32(alto);
    aurora::gx::fifo::write_u32(GX_TF_RGBA8_);
    aurora::gx::fifo::write_u8(mipmap);
    aurora_sub(GXTRAD_LOAD_COPY_DEST);
    aurora::gx::fifo::write_u64(reinterpret_cast<uintptr_t>(destino));
    aurora::gx::fifo::write_u8(0x61);
    aurora::gx::fifo::write_u32((0x52u << 24) | 3u); /* RKO (06/11/26 21:11) — T7.18 (A): con la pinza de la copia al XFB del juego */
    const AuroraReadbackCopySrc src{CAP_CLAVE, destino};
    return aurora::gx::readback::capture_copies(c.flujo, &src, 1) != 0;
}

/* RKO (06/11/26 16:54) — T7.17 (B): el antiparpadeo. En la consola el filtro vertical (GXSetCopyFilter: BP 0x53/0x54) se aplica en cada
 * copia del EFB, también en la copia al XFB, que es lo que se ve. gxtrad no manda la copia al XFB a aurora (termina el frame) y
 * aurora presenta el EFB; con el filtro, se hace aquí una copia del EFB como la del XFB (rectángulo entero, pinza arriba y abajo,
 * bits 0-1 del BP 0x52, sin borrar) y aurora presenta esa copia (GX_AURORA_PRESENT_COPY). La clave, como la de las capturas,
 * es una dirección del host que no es de la RAM del juego. */
uint8_t g_destino_presentar[32];

void filtro_copias(bool si) {
    aurora_sub(AURORA_FILTRO_COPIAS);
    aurora::gx::fifo::write_u8(si ? 1 : 0);
}

void presentar_copia() {
    aurora_sub(GXTRAD_LOAD_COPY_SRC);
    aurora::gx::fifo::write_u32(0);
    aurora::gx::fifo::write_u32(0);
    aurora::gx::fifo::write_u32(CAP_ANCHO);
    aurora::gx::fifo::write_u32(CAP_ALTO);
    aurora_sub(GXTRAD_LOAD_COPY_DST);
    aurora::gx::fifo::write_u32(CAP_ANCHO);
    aurora::gx::fifo::write_u32(CAP_ALTO);
    aurora::gx::fifo::write_u32(GX_TF_RGBA8_);
    aurora::gx::fifo::write_u8(0);
    aurora_sub(GXTRAD_LOAD_COPY_DEST);
    aurora::gx::fifo::write_u64(reinterpret_cast<uintptr_t>(g_destino_presentar));
    aurora::gx::fifo::write_u8(0x61);
    aurora::gx::fifo::write_u32((0x52u << 24) | 3u); /* pinza arriba y abajo, como la de GXCopyDisp del juego (0x004803) */
    aurora_sub(AURORA_PRESENTAR_COPIA);
    aurora::gx::fifo::write_u64(reinterpret_cast<uintptr_t>(g_destino_presentar));
}

/* RKO (11/11/26 19:48) — T7.21a (B): la copia de pantalla de la pausa con imagen (aurora_comun.hpp). La misma copia que presentar_copia (el
 * EFB lógico entero a RGBA8, sin borrar, con la pinza de la copia al XFB), con otra clave y sin GX_AURORA_PRESENT_COPY: el frame
 * sigue presentando el EFB. No cambia el EFB ni el estado de GX de aurora (como las capturas, que hacen lo mismo). */
uint8_t g_destino_pausa[32];

void guardar_copia() {
    aurora_sub(GXTRAD_LOAD_COPY_SRC);
    aurora::gx::fifo::write_u32(0);
    aurora::gx::fifo::write_u32(0);
    aurora::gx::fifo::write_u32(CAP_ANCHO);
    aurora::gx::fifo::write_u32(CAP_ALTO);
    aurora_sub(GXTRAD_LOAD_COPY_DST);
    aurora::gx::fifo::write_u32(CAP_ANCHO);
    aurora::gx::fifo::write_u32(CAP_ALTO);
    aurora::gx::fifo::write_u32(GX_TF_RGBA8_);
    aurora::gx::fifo::write_u8(0);
    aurora_sub(GXTRAD_LOAD_COPY_DEST);
    aurora::gx::fifo::write_u64(reinterpret_cast<uintptr_t>(g_destino_pausa));
    aurora::gx::fifo::write_u8(0x61);
    aurora::gx::fifo::write_u32((0x52u << 24) | 3u);
}

/* RKO (13/11/26 07:38) — T7.22b (A): la misma copia que guardar_copia, a ancho_captura()×480 con la reducción por caja (el byte de mipmap, como la
 * captura canónica): a escala 1 en 16:9 es el EFB tal cual */
void guardar_copia_lectura() {
    aurora_sub(GXTRAD_LOAD_COPY_SRC);
    aurora::gx::fifo::write_u32(0);
    aurora::gx::fifo::write_u32(0);
    aurora::gx::fifo::write_u32(CAP_ANCHO);
    aurora::gx::fifo::write_u32(CAP_ALTO);
    aurora_sub(GXTRAD_LOAD_COPY_DST);
    aurora::gx::fifo::write_u32(g_cap_ancho);
    aurora::gx::fifo::write_u32(CAP_ALTO);
    aurora::gx::fifo::write_u32(GX_TF_RGBA8_);
    aurora::gx::fifo::write_u8(1);
    aurora_sub(GXTRAD_LOAD_COPY_DEST);
    aurora::gx::fifo::write_u64(reinterpret_cast<uintptr_t>(g_destino_lectura));
    aurora::gx::fifo::write_u8(0x61);
    aurora::gx::fifo::write_u32((0x52u << 24) | 3u);
}

void presentar_guardada(bool de_antiparpadeo) {
    aurora_sub(AURORA_PRESENTAR_COPIA);
    aurora::gx::fifo::write_u64(reinterpret_cast<uintptr_t>(de_antiparpadeo ? g_destino_presentar : g_destino_pausa));
}

/* RGBA8 de GX (teselas de 4×4: 32 bytes de AR y 32 de GB) → RGB lineal, y PNG */
bool escribir_png(const char* ruta, const uint8_t* gx) { return escribir_png(ruta, gx, CAP_ANCHO, CAP_ALTO); }

/* RKO (06/11/26 21:11) — T7.18 (A): de cualquier tamaño (la nativa; teselas de 4×4 completas en el búfer de GX) */
bool escribir_png(const char* ruta, const uint8_t* gx, uint32_t ancho, uint32_t alto) {
    std::vector<uint8_t> rgb((size_t)ancho * alto * 3);
    const uint32_t tx_n = (ancho + 3) / 4;
    for (uint32_t y = 0; y < alto; y++)
        for (uint32_t x = 0; x < ancho; x++) {
            const uint8_t* t = gx + ((size_t)(y / 4) * tx_n + x / 4) * 64;
            const uint32_t i = (y % 4) * 4 + x % 4;
            uint8_t* o = &rgb[((size_t)y * ancho + x) * 3];
            o[0] = t[2 * i + 1];      /* R (A va en t[2i]) */
            o[1] = t[32 + 2 * i];     /* G */
            o[2] = t[32 + 2 * i + 1]; /* B */
        }
    FILE* f = std::fopen(ruta, "wb");
    if (!f) return false;
    png_structp png = png_create_write_struct(PNG_LIBPNG_VER_STRING, nullptr, nullptr, nullptr);
    png_infop info = png ? png_create_info_struct(png) : nullptr;
    if (!png || !info || setjmp(png_jmpbuf(png))) {
        png_destroy_write_struct(&png, &info);
        std::fclose(f);
        return false;
    }
    png_init_io(png, f);
    png_set_IHDR(png, info, ancho, alto, 8, PNG_COLOR_TYPE_RGB, PNG_INTERLACE_NONE, PNG_COMPRESSION_TYPE_DEFAULT,
                 PNG_FILTER_TYPE_DEFAULT);
    png_write_info(png, info);
    for (uint32_t y = 0; y < alto; y++) png_write_row(png, &rgb[(size_t)y * ancho * 3]);
    png_write_end(png, nullptr);
    png_destroy_write_struct(&png, &info);
    return std::fclose(f) == 0;
}

void Capturas::pedir(uint32_t frame, uint32_t presentado) {
    /* RKO (06/11/26 21:11) — T7.18 (A): la canónica y/o la nativa, según modo (cada una con su flujo y su copia) */
    for (const TipoCaptura tipo : {TipoCaptura::CANONICA, TipoCaptura::NATIVA}) {
        if (tipo == TipoCaptura::CANONICA ? !modo.canonica : !modo.nativa) continue;
        Captura c;
        c.frame = frame, c.presentado = presentado;
        if (pedir_captura(c, tipo, modo.reduccion)) pendientes.push_back(c);
        else {
            mal++;
            std::fprintf(stderr, "%s: aurora no acepta la captura%s del frame %u\n", prog, tipo == TipoCaptura::NATIVA ? " nativa" : "",
                         frame);
            aurora::gfx::readback::destroy_stream(c.flujo);
        }
    }
}

/* RKO (11/11/26 19:48) — T7.21a (B): la lectura de la copia guardada de la pausa (o de la del antiparpadeo), sin copia nueva: el mismo
 * readback que las capturas sobre una copia que ya existe en aurora. Para las pruebas con la oculta (interfaz.cpp). */
void Capturas::pedir_guardada(uint32_t frame, uint32_t presentado, bool de_antiparpadeo) {
    Captura c;
    c.frame = frame, c.presentado = presentado, c.tipo = TipoCaptura::PAUSA;
    c.flujo = aurora::gfx::readback::create_stream();
    /* RKO (13/11/26 07:38) — T7.22b (A): a 16:9, la copia de guardar_copia_lectura (sin el filtro del antiparpadeo) */
    const bool ancha = g_cap_ancho != CAP_ANCHO;
    c.ancho = g_cap_ancho;
    const AuroraReadbackCopySrc src{CAP_CLAVE, ancha ? g_destino_lectura : de_antiparpadeo ? g_destino_presentar : g_destino_pausa};
    if (aurora::gx::readback::capture_copies(c.flujo, &src, 1) != 0) pendientes.push_back(c);
    else {
        mal++;
        std::fprintf(stderr, "%s: aurora no acepta la lectura de la copia de la pausa del frame %u\n", prog, frame);
        aurora::gfx::readback::destroy_stream(c.flujo);
    }
}

void Capturas::describir() const {
    /* fuera de un frame: el tamaño del EFB de la ventana (get_render_target_size mira el paquete del frame en curso, que aún no
     * existe: violación de segmento); dentro, los dos coinciden */
    const AuroraWindowSize ws = aurora::window::get_window_size();
    const uint32_t w = ws.fb_width, h = ws.fb_height;
    /* RKO (13/11/26 07:38) — T7.22b (A): con el 16:9, la canónica de 853×480 */
    const bool escala1 = w == g_cap_ancho && h == CAP_ALTO;
    const std::string can = std::string("canónica ") + std::to_string(g_cap_ancho) + "×480";
    std::string t;
    if (modo.canonica)
        t += escala1 ? can + " (escala 1: el EFB tal cual)"
                     : can + " reducida desde " + std::to_string(w) + "×" + std::to_string(h) + " por " +
                           nombre_reduccion(modo.reduccion) + (modo.reduccion == Reduccion::PUNTO ? " (la de T7.14-T7.17)" : "");
    if (modo.nativa) t += std::string(t.empty() ? "" : " + ") + "nativa " + std::to_string(w) + "×" + std::to_string(h) + " (_nativa.png)";
    std::fprintf(stderr, "%s: capturas: %s\n", prog, t.c_str());
}

void Capturas::sondear(bool forzar_fin) {
    for (size_t i = 0; i < pendientes.size();) {
        Captura& c = pendientes[i];
        const auto pk = aurora::gfx::readback::latest(c.flujo);
        if (!pk && !forzar_fin) {
            i++;
            continue;
        }
        bool bien = false;
        if (pk) {
            const auto* o = pk->find(CAP_CLAVE);
            /* RKO (06/11/26 21:11) — T7.18 (A): RGBA8 en teselas de 4×4 completas (64 bytes cada una) */
            if (o && o->payloadSize == ((c.ancho + 3) / 4) * ((c.alto + 3) / 4) * 64) {
                char ruta[4096];
                std::snprintf(ruta, sizeof ruta, "%s/%s_f%03u%s.png", dir, base.c_str(), c.frame,
                              c.tipo == TipoCaptura::NATIVA ? "_nativa" : c.tipo == TipoCaptura::PAUSA ? "_pausa" : "");
                bien = escribir_png(ruta, pk->payload_of(*o).data(), c.ancho, c.alto);
                /* RKO (11/11/26 19:48) — T7.21a (B): los píxeles, a quien los pida (la capa de interfaz: _sobre.png) */
                if (llegada != nullptr && c.tipo != TipoCaptura::NATIVA) llegada(c, pk->payload_of(*o).data());
                std::fprintf(stderr, "%s: captura del frame %u%s %s\n", prog, c.frame, bien ? " →" : ": no se pudo escribir", ruta);
            }
        }
        if (!bien) {
            mal++;
            if (!pk) std::fprintf(stderr, "%s: la captura del frame %u no llegó\n", prog, c.frame);
        } else {
            ok++;
        }
        aurora::gfx::readback::destroy_stream(c.flujo);
        pendientes.erase(pendientes.begin() + (long)i);
    }
}

/* ------------------------------------------------------------------ reloj ---- */
int64_t reloj_ns() {
    timespec t;
    clock_gettime(CLOCK_MONOTONIC, &t);
    return (int64_t)t.tv_sec * 1000000000LL + t.tv_nsec;
}
int64_t limite_ns(uint64_t n) { return (int64_t)n * PERIODO_NS + (int64_t)(n / 3); }
void dormir_hasta(int64_t t) {
    timespec ts{t / 1000000000LL, t % 1000000000LL};
    while (clock_nanosleep(CLOCK_MONOTONIC, TIMER_ABSTIME, &ts, nullptr) == EINTR) {}
}
void dormir_ms(int ms) { dormir_hasta(reloj_ns() + (int64_t)ms * 1000000LL); }

/* RKO (11/11/26 14:00) — T7.20 (A): la espera híbrida. Con solo clock_nanosleep (holgura a 1 µs), el despertar llega a su hora
 * casi siempre, pero con la ventana visible y el escritorio en uso ~10 % de los frames se despiertan 0,2-0,3 ms tarde, a rachas
 * (T7.2 y las sesiones de T7.16-T7.17: «retraso sobre el límite» p99 225-315 µs). Aquí se duerme hasta t − margen y el resto se
 * espera girando (reloj_ns por el vDSO + pausa de CPU): lo que el núcleo tarde en despertar el hilo cae dentro del margen y
 * el instante de salida es el del reloj. Cuesta, como mucho, margen / periodo de un núcleo (500 µs: 3 %). El margen es
 * SCON4_VENTANA_ESPERA (µs, 0-16000; 0 = solo dormir, lo de hasta T7.19). Vale para scon4-core --ventana y para el Limitador de
 * dffview y hsdview: solo cambia el ritmo. La pausa de CPU es la única pieza que depende de la arquitectura (x86: _mm_pause; ARM:
 * yield; si no, nada).
 * RKO (11/11/26 14:32) — T7.20 (A): el valor por defecto, 500 µs, sale de las medidas (build/t720/a/borrador.md; oculta, limitador,
 * nice 10, escritorio en uso; vscom, sg4_vscom y sg4_4p, 3000 frames): |intervalo − periodo| p99 de 238-272 µs con 0 a 3-6 µs con
 * 500 (300: 30-40 µs; 1000: 0,1 µs), por 2,9 % de un núcleo de espera activa (300: 1,7 %; 1000: 5,9 %). Con la CPU disputada (el
 * port en 4 hilos con otros 4 al 50 %), 500 deja el p99 en 290-350 µs (0: 830-900) y hace falta 1000 (3-9 µs): ahí, subir la
 * variable. Lo que queda por encima del margen es el hilo expulsado MIENTRAS gira (con nice 10 pesa poco frente a otros). */
namespace {
int64_t g_espera_ns = ESPERA_DEFECTO_US * 1000;

inline void pausa_cpu() {
#if defined(__x86_64__) || defined(__i386__) || defined(_M_X64) || defined(_M_IX86)
    _mm_pause();
#elif defined(__aarch64__) || defined(__arm__)
    __asm__ __volatile__("yield");
#endif
}
} // namespace

bool leer_espera(const char* prog) {
    const char* v = std::getenv("SCON4_VENTANA_ESPERA");
    if (v == nullptr || *v == '\0') return true;
    char* fin = nullptr;
    errno = 0;
    const long us = std::strtol(v, &fin, 10);
    if (errno != 0 || fin == v || *fin != '\0' || us < 0 || us > 16000) {
        std::fprintf(stderr, "%s: SCON4_VENTANA_ESPERA=%s no vale (µs de espera activa antes de cada frame, 0-16000; 0 = solo "
                             "dormir)\n", prog, v);
        return false;
    }
    g_espera_ns = (int64_t)us * 1000;
    return true;
}

int64_t espera_margen_ns() { return g_espera_ns; }

int64_t esperar_preciso(int64_t t) {
    int64_t ahora = reloj_ns();
    if (ahora >= t) return 0;
    if (t - ahora > g_espera_ns) {
        dormir_hasta(t - g_espera_ns);
        ahora = reloj_ns();
        if (ahora >= t) return 0; /* despertó tarde, más que el margen */
    }
    const int64_t a0 = ahora;
    while ((ahora = reloj_ns()) < t) pausa_cpu();
    return ahora - a0;
}

int64_t cpu_hilo_ns() {
    timespec t;
    clock_gettime(CLOCK_THREAD_CPUTIME_ID, &t);
    return (int64_t)t.tv_sec * 1000000000LL + t.tv_nsec;
}

void Limitador::esperar() {
    const int64_t ahora = reloj_ns();
    if (ancla == 0) ancla = ahora, n = 0;
    else {
        const int64_t t = ancla + limite_ns(++n);
        if (ahora < t) esperar_preciso(t); /* RKO (11/11/26 14:00) — T7.20 (A): antes dormir_hasta */
        else if (ahora - t > 2 * PERIODO_NS) ancla = ahora, n = 0; /* muy atrás: se reancla */
    }
}

} // namespace ac
