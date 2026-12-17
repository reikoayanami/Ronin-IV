/* RKO (23/10/26 18:38) — T7.6: dffview, el visor de FIFO logs de Dolphin (.dff) con aurora (spike dffview, ADR 006; docs/f7/imagen.md
 * §4.1). Solo preset linux-gcc-ventana.
 *
 *   dffview FICHERO.dff [--frame N] [--frames N] [--texto FICH] [--capturas DIR [--cada K]] [--entero] [--sin-limite]
 *                       [--asincrono] [--datos DIR]
 *
 * Abre la ventana de aurora, carga el .dff (port/src/gfx/dff.h), emite el estado inicial y reproduce los frames en bucle a
 * 59,94 Hz (limitador propio con el reloj del host, sin vsync, como ventana.c). Cada frame del .dff es un frame de aurora:
 * aurora_begin_frame, la FIFO del frame por trozos entre actualizaciones de memoria (dff_repro_trozo: se aplica la
 * actualización a la RAM del visor y el trozo pasa por gxtrad → aurora::gx::fifo, y drain para que el hilo de FIFO de aurora
 * lea la RAM antes de la siguiente actualización), y aurora_end_frame, que presenta el EFB. La copia de pantalla (BP 0x52 con
 * el bit 14) es la última orden de cada frame grabado: gxtrad la quita y la cuenta (fin_frame).
 * Cada trozo es una llamada a gxtrad_frame (para gxtrad, un «frame»): así vuelve a calcular la versión de las texturas y TLUT y
 * a emitir los arrays tras cada cambio de la RAM. Las actualizaciones de TEXTURA van al empezar el frame (DffRepro.texturas_antes):
 * Dolphin las graba en la orden de estado siguiente al dibujo que las usa (dff.h).
 *
 * La RAM es un búfer del host (DffRepro: MEM1 + la copia de la TMEM detrás), no la RAM de consola de scon4-core: la GxMemView
 * de gxtrad apunta a él. aurora escribe solo en --datos (por defecto <carpeta del ejecutable>/dffview-datos: user, cache y la
 * caché de sombreadores de Mesa), nunca en ~/.local/share.
 *
 *  --frame N     quedarse en el frame N (los frames 0..N-1 se pasan antes por gxtrad sin salida, para el registro y la RAM)
 *  --frames N    salir tras presentar N frames
 *  --texto FICH  texto canónico de gxdec de cada frame (una vez por frame, con una línea «# frame N»)
 *  --capturas D  PNG de los frames presentados (en la primera pasada; con --cada K, uno de cada K): al final del frame se
 *                inyecta una copia del EFB a textura (RGBA8, 640×480, sin borrar, con un destino que no es de la RAM) y se pide
 *                su lectura con el readback de aurora (gx/readback.hpp); llega unos frames después y se escribe con libpng
 *  --antiparpadeo (RKO 06/11/26 16:55 — T7.17, B) el filtro vertical de las copias (BP 0x53/0x54; parche de aurora 0007), como
 *                SCON4_VENTANA_ANTIPARPADEO en directo: en las copias del .dff y en las capturas (no en la ventana)
 *  --entero      aplicar de golpe las actualizaciones de cada frame (dff_repro_frame_entero) en vez de por trozos. RKO (06/11/26 11:26) —
 *                T7.17 (B): si el frame lleva un prólogo (DFF_BP52_PROLOGO de dff.h), cada frame del juego de dentro va de golpe y en
 *                su propio frame de aurora (sin captura), como en directo
 *  --sin-limite  sin el limitador de 59,94 Hz
 *  --asincrono   no pedir a aurora que espere a compilar los pipelines (por defecto los dibujos esperan: GX_AURORA_SET_DRAWS_
 *                BLOCKING, para que ningún frame salga sin geometría mientras compila)
 *  --datos DIR   carpeta de datos de aurora
 * Diagnóstico: --detalle (tiempos y estadísticas de aurora por frame), --solo-borrado (sin el .dff: solo un color de borrado
 * magenta, para probar las capturas), --quitar-dibujos A-B (T7.10: los dibujos A..B de cada frame, contados desde 0, pasan a
 * NOP; repetible; para buscar qué dibujo pinta una zona), --xf-inicio
 * DIR:W,W,… (T7.10: una escritura de XF, en hex, al empezar cada frame; p. ej. la proyección que falta en un .dff), --volcar-texturas (aurora escribe un DDS de cada textura que decodifica en
 * <datos>/cache/texture_dumps) y --forzar-bp RR:VVVVVV (repetible: cada escritura del BP RR sale con el valor V).
 * Teclas: Esc o Q, salir; espacio, pausa; → con la pausa puesta, un frame.
 * RKO (24/10/26 19:22) — T7.10 (B): capturas por lotes y sin ventana visible (oráculo de imagen, tools/oracle/img_cmp.py).
 *  --lote L      reproduce los frames del .dff en orden desde el 0, una sola pasada y sin limitador, captura los de la lista L
 *                (desde 0; «0,15,30,45» o rangos con paso, «0-59/5») y sale cuando han llegado todas. Necesita --capturas.
 *                Es la misma secuencia que el FIFO Player de Dolphin de una pasada (dolphin_nogui.sh run --dff-frames L).
 *  --oculta      sin ventana visible: la ventana de SDL se crea oculta y nunca se muestra (SDL_ShowWindow de aurora no hace
 *                nada, ver más abajo), la superficie se suelta tras dimensionar el EFB y los frames se empiezan sin ella
 *                (empezar_frame): aurora dibuja, copia y lee igual, pero no presenta. En Wayland, una ventana sin mostrar
 *                no tiene rol de xdg_toplevel: el compositor no la ve ni la coloca.
 *  --escala K    resolución interna del EFB de aurora: K × 640×480 (set_frame_buffer_scale; con 4:3). 0 = la de la
 *                ventana (lo de antes; depende de lo que le dé el compositor). Por defecto 1 con --lote u --oculta (como el
 *                Dolphin del oráculo, a 1×) y 0 en el visor interactivo. Con K = 1 la captura sale igual con la ventana
 *                visible que oculta, sea cual sea el tamaño de la ventana.
 *
 * Estado al empezar cada pasada del bucle (y en cada repetición de --frame N): el registro de gxdec del inicio del frame
 * (gxtrad_restaurar) y las TLUT cargadas en ese momento (una carga BP 0x64 + 0x65 por ranura, como dff_estado_fifo con
 * DFF_ESTADO_TLUT; para el frame 0, son las de la TMEM grabada). La RAM la rehace dff_repro_frame.
 * RKO (05/11/26 14:36) — T7.13 (B): el registro de aurora, el arranque, --oculta, las capturas, --lote y el reloj pasan a
 * aurora_comun.{hpp,cpp} (los comparte hsdview); dffview hace lo mismo que antes (misma captura de build/t76/titulo.dff).
 * RKO (06/11/26 21:11) — T7.18 (A): la captura canónica y la nativa (aurora_comun.cpp, «capturas»), como scon4-core:
 *  --reduccion R  cómo se reduce la captura canónica (640×480) desde --escala K ≠ 1: «caja» (por defecto: la media de la huella
 *                K×K, la copia del EFB con reducción de aurora) o «punto» (la de T7.14-T7.17: el píxel más cercano al centro). A
 *                escala 1 las dos son la misma imagen. = SCON4_VENTANA_CAPTURA_REDUCCION
 *  --nativa      además, <base>_fNNN_nativa.png: el EFB entero a la resolución interna, sin reducir (= SCON4_VENTANA_CAPTURA_NATIVA=1)
 *  --solo-nativa solo la nativa (= SCON4_VENTANA_CAPTURA_NATIVA=solo)
 * RKO (03/12/26 01:20) — T9.11 (B): las referencias de aurora a 16:9 y a la pantalla de la Vita (960×544, 720×408), como la ventana del port:
 *  --aspecto W:H  el EFB físico a ese aspecto (con --escala K: alto round(480·K), ancho round(alto·W/H); aurora_comun.cpp, tam_efb), la
 *                captura canónica a round(480·W/H)×480 y, antes de cada frame, gxtrad_ancho(1, k) con k = (640/480)·(alto/ancho) del EFB
 *                físico y gxtrad_marcador(0) (el marcador centrado, el de por defecto), como ventana_aurora.cpp (ajustar_formato) y
 *                port/tests/gxtrad_flujo.c. Sin la opción, nada cambia.
 * Y un .dff con prólogo (SCON4_GXFIFO_DFF_PREVIO: frames del juego dentro del frame 0) pide --entero: por trozos el prólogo
 * entero va a un frame de aurora y desborda su «storage» de 8 MiB (abort sin mensaje, T7.17); ahora dffview lo dice y sale con 2.
 * RKO (07/11/26 08:15) — T7.19 (B): el estado de GX serializable (estado_gx.h; imagen.md §3.6) y su prueba bit a bit con .dff reales:
 *  --estado-guardar N:FICH  al terminar el frame N (primera pasada), el estado de GX (registro de gxdec, mapa de TLUT) a FICH
 *                (formato de estado_gx.h, 9400 bytes)
 *  --estado-cargar N:FICH   empieza con un traductor NUEVO (y una aurora nueva: otro proceso) en el estado de FICH, guardado al
 *                terminar el frame N: la RAM del visor se rehace hasta el frame N (dff_repro), el primer frame de aurora reemite el
 *                estado entero (estado_gx_restaurar) y se presenta desde el N+1. No va con --frame.
 *  --resimular K con --estado-cargar: los frames N+1..N+K pasan antes por gxtrad_analizar («análisis sin dibujar»: registro y TLUT,
 *                sin salida) y se reemite el estado al que se llega; se presenta desde el N+K+1 (el rollback de imagen.md §3.6)
 *                La reemisión va en un frame de aurora propio, antes del primero que se presenta (sin captura): aurora toma el
 *                color y la Z de borrado del EFB del frame al EMPEZARLO (lib/gfx/recording.cpp, begin_recording), así que, dentro del
 *                primer frame, ese frame se borraría con lo que aurora tuviera antes (su valor inicial en un proceso nuevo).
 *  --dibujar-ultimos R (RKO 07/11/26 08:34 — T7.19, B) con --resimular K (R <= K): de los K frames resimulados, los R últimos se DIBUJAN
 *                (sin capturarlos) en vez de analizarse: así se rehacen las copias del EFB a textura que el frame N+K+1 lee de los
 *                anteriores (el aura y la estela de la copia de pantalla), que el análisis no puede hacer (viven solo en aurora)
 *  --reemitir-en-frame (diagnóstico) la reemisión dentro del primer frame presentado, antes de su FIFO (para medir lo de arriba)
 *  --estado-medir en la primera pasada, por frame: el coste de tomar + guardar, de cargar + restaurar en un traductor nuevo (sin
 *                aurora: sumidero nulo) y de analizar la FIFO del frame (en una copia del traductor del inicio del frame), y si el
 *                estado que deja el análisis es el mismo que el que deja el dibujo (con --entero; informe al final)
 * Prueba bit a bit: la misma --lote con --capturas, una vez seguida con --estado-guardar N:F y otra con --estado-cargar N:F (y
 * --resimular K); las capturas de los frames > N+K tienen que salir iguales píxel a píxel (receta en build/t719/b/). */
#include "aurora_comun.hpp"
#include "dff.h"
#include "estado_gx.h" /* RKO (07/11/26 08:15) — T7.19 (B) */
#include "gxdec.h"
#include "gxtrad.h"

#include <aurora/aurora.h>
#include <aurora/event.h>
#include <aurora/gfx.h>

#include "gx/fifo.hpp" /* interna de aurora (lib): la FIFO que lee su procesador de órdenes */

#include <SDL3/SDL_events.h>
#include <SDL3/SDL_filesystem.h>

#include <algorithm> /* RKO (07/11/26 08:16) — T7.19 (B): std::max */
#include <cmath>     /* RKO (03/12/26 01:21) — T9.11 (B): std::lround (--aspecto) */
#include <cerrno>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <string>
#include <vector>

namespace {

using ac::actualizar;
using ac::aurora_sub;
using ac::dormir_ms;
using ac::empezar_frame;
using ac::expandir_lote;
using ac::reloj_ns;
using ac::sumidero;

/* ------------------------------------------------------------------ opciones ---- */
struct Opciones {
    const char* ruta = nullptr;
    long frame_fijo = -1;
    long max_frames = 0;
    const char* texto = nullptr;
    const char* capturas = nullptr;
    long cada = 1;
    bool entero = false, sin_limite = false, asincrono = false, detalle = false, solo_borrado = false,
         volcar_texturas = false;
    bool antiparpadeo = false; /* RKO (06/11/26 16:55) — T7.17 (B) */
    ac::ModoCaptura modo{};    /* RKO (06/11/26 21:11) — T7.18 (A): --reduccion, --nativa, --solo-nativa */
    const char* datos = nullptr;
    std::vector<std::pair<uint8_t, uint32_t>> forzar_bp; /* --forzar-bp RR:VVVVVV (diagnóstico) */
    /* RKO (24/10/26 19:22) — T7.10 (B) */
    const char* lote = nullptr; /* --lote L (texto; se expande tras abrir el .dff) */
    bool oculta = false;
    float escala = -1.f;        /* --escala K; < 0 = por defecto (1 con --lote/--oculta, 0 si no) */
    float aspecto = 0.f;        /* RKO (03/12/26 01:20) — T9.11 (B): --aspecto W:H (0 = el 4:3 de siempre) */
    std::vector<std::pair<uint32_t, uint32_t>> quitar; /* --quitar-dibujos A-B (diagnóstico; n.º de dibujo en el frame) */
    std::vector<uint8_t> xf_inicio; /* RKO (24/10/26 19:43) — T7.10 (B): --xf-inicio DIR:W,W… (órdenes XF ya codificadas, BE) */
    /* RKO (07/11/26 08:15) — T7.19 (B): el estado de GX (--estado-guardar, --estado-cargar, --resimular, --estado-medir) */
    long guardar_n = -1, cargar_n = -1, resimular = 0, dibujar_ultimos = 0;
    const char* guardar = nullptr;
    const char* cargar = nullptr;
    bool medir = false, en_frame = false;
};

void uso(const char* p) {
    std::fprintf(stderr,
                 "uso: %s FICHERO.dff [--frame N] [--frames N] [--texto FICH] [--capturas DIR [--cada K]] [--entero]\n"
                 "        [--sin-limite] [--asincrono] [--datos DIR] [--detalle] [--solo-borrado]\n"
                 "        [--volcar-texturas] [--forzar-bp RR:VVVVVV]... [--lote L] [--oculta] [--escala K] [--antiparpadeo]\n"
                 "        [--reduccion caja|punto] [--nativa | --solo-nativa] [--aspecto W:H]\n"
                 "        [--estado-guardar N:FICH] [--estado-cargar N:FICH [--resimular K] [--reemitir-en-frame]] [--estado-medir]\n",
                 p);
}

/* ------------------------------------------------------------------ el visor ---- */
struct Estadisticas {
    uint32_t frames = 0, ordenes = 0, dibujos = 0, vertices = 0, trozos = 0, fines = 0, sin_fin = 0;
    uint32_t frames_error = 0, err_frame = 0, err_pos = 0, err_prof = 0, err_trozo_pos = 0;
    int err_rc = 0, err_op = -1;
    GxTradStats tr = {};
    uint64_t ns_cpu = 0; /* traducir y escribir en la FIFO de aurora (sin drain ni presentar) */
    uint64_t ns_frame = 0;
    /* RKO (05/11/26 20:10) — T7.14 (R): INVAL_VTX de reproducir (actualización sobre un array ya subido) hechas y saltadas por el
     * presupuesto del frame */
    uint32_t inval = 0, inval_saltadas = 0, frames_inval_saltadas = 0;
    uint32_t prologo = 0; /* RKO (06/11/26 11:26) — T7.17 (B): frames del juego de los prólogos (cortes DFF_BP52_PROLOGO) con --entero */
    /* RKO (07/11/26 08:15) — T7.19 (B): el estado de GX. Guardar/cargar/restaurar de verdad (una vez) y, con --estado-medir, por frame */
    uint64_t ns_guardar = 0, ns_cargar = 0, ns_resim = 0, ns_restaurar = 0;
    uint32_t n_resim = 0, bytes_restaurar = 0;
    uint64_t m_guardar = 0, m_restaurar = 0, m_analizar = 0, m_max_guardar = 0, m_max_restaurar = 0, m_max_analizar = 0;
    uint32_t m_frames = 0, m_distintos = 0, m_primero_distinto = 0;
};

void sumar(GxTradStats& a, const GxTradStats& b) {
    a.arrays += b.arrays, a.texobj += b.texobj, a.tlut += b.tlut, a.copias += b.copias;
    a.xf_reescritas += b.xf_reescritas, a.dibujos_recortados += b.dibujos_recortados;
    a.dibujos_quitados += b.dibujos_quitados, a.tlut_sin_ranura += b.tlut_sin_ranura, a.tex_fuera += b.tex_fuera;
    a.lod_corregidos += b.lod_corregidos, a.bytes_hash += b.bytes_hash;
}

struct TlutRanura {
    uint32_t dir, entradas, fmt;
    uint8_t cargada;
};

/* --forzar-bp: posiciones (en el trozo) de las escrituras BP a parchear; las DL no existen en un .dff (van en línea) */
struct Parche {
    const Opciones* op;
    std::vector<std::pair<uint32_t, uint32_t>> pos_valor;
    /* RKO (24/10/26 19:34) — T7.10 (B): --quitar-dibujos: n.º de dibujo dentro del frame (sigue entre trozos) y los que se borran */
    uint32_t* n_dib = nullptr;
    std::vector<std::pair<uint32_t, uint32_t>> pos_len;
};
int parche_visitar(void* ud, const GxRegFile*, const GxCmd* c) {
    Parche* pa = static_cast<Parche*>(ud);
    if (c->tipo == GXDEC_BP && c->prof == 0)
        for (const auto& [reg, valor] : pa->op->forzar_bp)
            if (c->reg == reg) pa->pos_valor.emplace_back(c->pos, valor);
    if (c->tipo == GXDEC_DIBUJO && c->prof == 0 && pa->n_dib != nullptr) {
        const uint32_t k = (*pa->n_dib)++;
        for (const auto& [a, b] : pa->op->quitar)
            if (k >= a && k <= b) pa->pos_len.emplace_back(c->pos, c->len);
    }
    return 0;
}

/* RKO (06/11/26 11:26) — T7.17 (B): las copias de pantalla de un prólogo (BP 0x52 con DFF_BP52_PROLOGO, fuera de las DL) */
int prologo_visitar(void* ud, const GxRegFile*, const GxCmd* c) {
    if (c->tipo == GXDEC_BP && c->prof == 0 && c->reg == 0x52 && (c->valor & DFF_BP52_PROLOGO) && c->len == 5)
        static_cast<std::vector<uint32_t>*>(ud)->push_back(c->pos);
    return 0;
}

struct Visor {
    Opciones op;
    Dff d{};
    DffRepro rp{};
    GxTrad tr{};
    GxDec txt{};          /* decodificador aparte para --texto (el visitante de gxtrad es suyo) */
    FILE* ftxt = nullptr;
    GxRegFile ini_regs{}; /* registro al empezar el frame inicial (0 o --frame N) */
    TlutRanura ini_tlut[GXTRAD_NTLUT]{};
    std::vector<uint8_t> tlut_fifo; /* cargas de TLUT que reponen ini_tlut */
    uint32_t inicial = 0;
    Estadisticas est;      /* de la primera pasada */
    std::vector<uint8_t> hecho; /* frames ya contados, volcados y capturados */
    ac::Capturas cap;      /* RKO (05/11/26 14:36) — T7.13 (B): pendientes, escritas y perdidas (cap.base = nombre del .dff
                            * sin carpeta ni extensión) */
    std::vector<uint8_t> lote; /* RKO (24/10/26 19:22) — T7.10 (B): frames de --lote (1 = capturar) */
    uint32_t lote_ultimo = 0;
    uint32_t prologo_f0 = 0; /* RKO (06/11/26 21:11) — T7.18 (A): copias DFF_BP52_PROLOGO en el frame 0 (frames del juego del prólogo) */
    /* RKO (07/11/26 08:15) — T7.19 (B): --estado-cargar: primer frame presentado y el estado que se reemite en él */
    uint32_t desde = 0;
    bool restaurar_pendiente = false;
    EstadoGx est_rest{};
};

int txt_visitar(void* ud, const GxRegFile*, const GxCmd* c) {
    FILE* f = static_cast<FILE*>(ud);
    char linea[1024];
    const int n = gxdec_texto(c, linea, sizeof linea);
    if (n >= 0) std::fprintf(f, "%s%s\n", linea, (size_t)n >= sizeof linea ? " …" : "");
    return 0;
}

/* BP de la FIFO: 0x61 + (reg << 24 | valor) */
void fifo_bp(std::vector<uint8_t>& v, uint32_t reg, uint32_t valor) {
    const uint32_t w = (reg << 24) | (valor & 0xFFFFFFu);
    v.push_back(0x61);
    v.push_back((uint8_t)(w >> 24)), v.push_back((uint8_t)(w >> 16)), v.push_back((uint8_t)(w >> 8)), v.push_back((uint8_t)w);
}

/* Lleva el registro y las TLUT del traductor (sin salida: el sumidero a NULL) al inicio del frame «inicial»; lo guarda en
 * ini_regs/ini_tlut y prepara las cargas de TLUT que lo reponen. */
int preparar_inicio(Visor& v) {
    static GxRegFile ref;
    const uint32_t n_est = dff_estado_fifo(&v.d, DFF_ESTADO_TLUT, nullptr, 0);
    std::vector<uint8_t> est(n_est);
    dff_estado_fifo(&v.d, DFF_ESTADO_TLUT, est.data(), n_est);
    dff_estado_regfile(&v.d, &ref);
    v.tr.sumidero = nullptr;
    gxtrad_restaurar(&v.tr, &ref);
    int rc = gxtrad_frame(&v.tr, est.data(), n_est, &v.rp.mem);
    if (rc != GXDEC_OK) {
        std::fprintf(stderr, "dffview: el estado inicial no pasa por gxtrad (%d en +%u)\n", rc, v.tr.es.dec.err_pos);
        return rc;
    }
    { /* RKO (06/11/26 21:11) — T7.18 (A): ¿lleva prólogo el frame 0? (con el registro del inicio, como reproducir con --entero) */
        static GxDec tmp;
        std::vector<uint32_t> cortes;
        tmp = v.tr.es.dec;
        gxdec_run(&tmp, v.d.frames[0].fifo, v.d.frames[0].fifo_tam, prologo_visitar, &cortes);
        v.prologo_f0 = (uint32_t)cortes.size();
    }
    for (uint32_t f = 0; f < v.inicial; f++) { /* hasta el frame fijo: registro y TLUT, sin dibujar */
        const uint8_t* p;
        uint32_t n;
        dff_repro_frame_entero(&v.rp, f, &p, &n);
        rc = gxtrad_frame(&v.tr, p, n, &v.rp.mem);
        if (rc != GXDEC_OK) std::fprintf(stderr, "dffview: frame %u (previo): gxtrad %d en +%u\n", f, rc, v.tr.es.dec.err_pos);
    }
    v.tr.sumidero = sumidero;
    v.ini_regs = v.tr.es.dec.r;
    v.tlut_fifo.clear();
    for (unsigned s = 0; s < GXTRAD_NTLUT; s++) {
        v.ini_tlut[s] = {v.tr.es.tlut[s].dir, v.tr.es.tlut[s].entradas, v.tr.es.tlut[s].fmt, v.tr.es.tlut[s].cargada};
        if (!v.tr.es.tlut[s].cargada) continue;
        uint32_t campo, lineas;
        dff_tlut_region(s, &campo, &lineas);
        (void)lineas;
        fifo_bp(v.tlut_fifo, 0x64, (v.tr.es.tlut[s].dir >> 5) & 0x1FFFFFu);
        fifo_bp(v.tlut_fifo, 0x65, campo | ((v.tr.es.tlut[s].entradas / 16u) << 10));
    }
    fifo_bp(v.tlut_fifo, 0x64, v.ini_regs.bp[0x64]);
    return GXDEC_OK;
}

/* Emite a aurora el estado del inicio (dentro de un frame de aurora: la carga de TLUT y lo demás se procesan en él). */
void emitir_inicio(Visor& v) {
    gxtrad_restaurar(&v.tr, &v.ini_regs);
    for (unsigned s = 0; s < GXTRAD_NTLUT; s++) {
        v.tr.es.tlut[s].dir = v.ini_tlut[s].dir, v.tr.es.tlut[s].entradas = v.ini_tlut[s].entradas;
        v.tr.es.tlut[s].fmt = v.ini_tlut[s].fmt, v.tr.es.tlut[s].cargada = v.ini_tlut[s].cargada;
    }
    gxtrad_frame(&v.tr, v.tlut_fifo.data(), (uint32_t)v.tlut_fifo.size(), &v.rp.mem);
    if (v.ftxt != nullptr) {
        gxdec_iniciar(&v.txt, &v.rp.mem);
        v.txt.r = v.ini_regs;
    }
}

/* Un frame del .dff a la FIFO de aurora. primera = primera vez que se reproduce (cuenta, vuelca el texto). */
void reproducir(Visor& v, uint32_t f, bool primera) {
    const DffFrame& fr = v.d.frames[f];
    const uint32_t ord0 = v.tr.es.dec.n_ordenes, dib0 = v.tr.es.dec.n_dibujos, vtx0 = v.tr.es.dec.n_vertices;
    uint32_t fines = 0, trozos = 0;
    bool error = false;
    GxTradStats st = {};
    const bool texto = primera && v.ftxt != nullptr;
    if (texto) std::fprintf(v.ftxt, "# frame %u\n", f);
    std::vector<uint8_t> copia;
    uint32_t n_dib = 0; /* --quitar-dibujos: dibujos del frame ya vistos */
    auto un_trozo = [&](const uint8_t* p, uint32_t n) {
        const uint8_t* const orig = p; /* posiciones en la FIFO del frame */
        trozos++;
        if (!v.op.forzar_bp.empty() || !v.op.quitar.empty()) { /* diagnóstico: el trozo con los BP o los dibujos cambiados */
            static GxDec tmp;
            Parche pa{&v.op, {}, &n_dib, {}};
            tmp = v.tr.es.dec;
            gxdec_run(&tmp, p, n, parche_visitar, &pa);
            copia.assign(p, p + n);
            for (const auto& [pos, valor] : pa.pos_valor) {
                copia[pos + 2] = (uint8_t)(valor >> 16), copia[pos + 3] = (uint8_t)(valor >> 8), copia[pos + 4] = (uint8_t)valor;
            }
            /* RKO (24/10/26 19:34) — T7.10 (B): un dibujo quitado (opcode, cuenta y vértices) pasa a NOP (0x00 de 1 byte) */
            for (const auto& [pos, len] : pa.pos_len) std::memset(&copia[pos], 0, len);
            p = copia.data();
        }
        const int64_t t0 = reloj_ns();
        const int rc = gxtrad_frame(&v.tr, p, n, &v.rp.mem);
        v.est.ns_cpu += primera ? (uint64_t)(reloj_ns() - t0) : 0;
        fines += v.tr.es.fin_frame;
        sumar(st, v.tr.st);
        if (rc != GXDEC_OK && primera) {
            if (!error && v.est.frames_error == 0) {
                v.est.err_frame = f, v.est.err_rc = rc, v.est.err_prof = v.tr.es.dec.err_prof;
                v.est.err_trozo_pos = v.tr.es.dec.err_pos;
                v.est.err_pos = (uint32_t)(orig - fr.fifo) + v.tr.es.dec.err_pos;
                v.est.err_op = v.tr.es.dec.err_prof == 0 && v.tr.es.dec.err_pos < n ? p[v.tr.es.dec.err_pos] : -1;
            }
            error = true;
        }
        if (texto) {
            const int rt = gxdec_run(&v.txt, p, n, txt_visitar, v.ftxt);
            if (rt != GXDEC_OK) std::fprintf(v.ftxt, "ERROR %d @%x (trozo en +%x)\n", rt, v.txt.err_pos, (unsigned)(orig - fr.fifo));
        }
    };
    /* RKO (06/11/26 11:26) — T7.17 (B): un frame con prólogo (dff_escritor.h, DFFW_PROLOGO) lleva dentro frames enteros del juego, cada uno
     * terminado en su copia de pantalla convertida (DFF_BP52_PROLOGO). Con --entero, cada uno es un frame de aurora, como en directo:
     * sus actualizaciones (texturas incluidas) de golpe antes de él, su FIFO sin esa copia (en directo la copia de pantalla no
     * llega a aurora: termina el frame) y aurora_end_frame + empezar_frame sin captura. Sin esto, un prólogo largo junta en un frame
     * de aurora más dibujos de los que caben en su «storage» de 8 MiB (abort con 16 frames de combate) y las actualizaciones de
     * todo el prólogo se aplicarían antes del primero de sus frames. Por trozos se queda como estaba (la marca pasa como una copia
     * a textura más). */
    std::vector<uint32_t> cortes;
    if (v.op.entero) {
        static GxDec tmp;
        tmp = v.tr.es.dec;
        gxdec_run(&tmp, fr.fifo, fr.fifo_tam, prologo_visitar, &cortes);
    }
    if (v.op.entero && !cortes.empty()) {
        const int ta = v.rp.texturas_antes;
        v.rp.texturas_antes = 0; /* las texturas de cada trozo, con su trozo (ya_aplicada las saltaría: hasta el final del frame) */
        dff_repro_frame(&v.rp, f);
        uint32_t ini = 0;
        for (const uint32_t c : cortes) {
            dff_repro_hasta(&v.rp, c);
            un_trozo(fr.fifo + ini, c - ini);
            aurora_end_frame();
            for (int i = 0; !empezar_frame(v.op.oculta); i++) { /* como el bucle principal: sin superficie, esperar */
                if (i == 500) {
                    std::fprintf(stderr, "dffview: frame %u: no se puede empezar el frame de aurora del prólogo\n", f);
                    v.rp.texturas_antes = ta;
                    return;
                }
                actualizar(v.op.oculta);
                dormir_ms(10);
            }
            ini = c + 5u;
            if (primera) v.est.prologo++;
        }
        dff_repro_hasta(&v.rp, fr.fifo_tam);
        v.rp.texturas_antes = ta;
        un_trozo(fr.fifo + ini, fr.fifo_tam - ini);
    } else if (v.op.entero) {
        const uint8_t* p;
        uint32_t n;
        dff_repro_frame_entero(&v.rp, f, &p, &n);
        un_trozo(p, n);
    } else {
        const uint8_t* p;
        uint32_t n;
        dff_repro_frame(&v.rp, f);
        uint32_t k0 = v.rp.sig;
        uint64_t gastado = 0; /* T7.14 (R): bytes que las INVAL_VTX de este frame hacen volver a subir (por lo alto) */
        bool saltadas = false;
        constexpr uint64_t INVAL_PRESUPUESTO = 4u << 20;
        while (dff_repro_trozo(&v.rp, &p, &n)) {
            /* RKO (05/11/26 20:08) — T7.14 (R): CP INVAL_VTX (0x48) si una actualización de memoria que precede al trozo cae dentro
             * de un array que gxtrad ya ha mandado a aurora. aurora solo vuelve a subir un array si cambian su dirección o su tamaño
             * (command_processor.cpp: cachedRange) o con INVAL_VTX; gxtrad lo reemite en cada trozo, pero desde que redondea su
             * tamaño a potencias de 2 (T7.14, asegurar_array) casi siempre con el MISMO tamaño, y aurora dibujaba con los vértices
             * de antes de la actualización (frame 0 de un .dff de combate de SG4JDA: triángulos negros enormes; con tamaños exactos
             * se salvaba por casualidad). Solo si se solapa: un INVAL_VTX por trozo vuelve a subir todos los arrays en cada uno y
             * desborda el «storage» fijo de aurora (8 MiB: abort) en los frames de miles de trozos (combate a 4 de SG4JDA). En
             * directo no hace falta: la RAM ya está entera cuando se traduce el frame.
             * Ni siquiera solapando basta en esos frames (cientos de actualizaciones sobre los mismos arrays: también aborta), así
             * que hay un presupuesto: cada INVAL_VTX cuenta lo que mide lo que aurora tendría que volver a subir (la suma de los
             * arrays mandados, por lo alto) y, pasados 4 MiB en el frame, ya no se invalida (se cuenta y sale en el informe: esos
             * dibujos pueden salir con vértices viejos, como antes de este arreglo). */
            bool invalidar = false;
            for (uint32_t k = k0; k < v.rp.sig && !invalidar; k++) {
                const DffAct& ac_ = fr.act[k];
                const uint32_t lo = ac_.dir & 0x01FFFFFFu, hi = lo + ac_.tam;
                for (unsigned a = 0; a < 16 && !invalidar; a++) {
                    const uint32_t b = v.tr.arr[a].base, t = v.tr.arr[a].tam;
                    invalidar = t != 0 && lo < b + t && b < hi;
                }
            }
            k0 = v.rp.sig;
            if (invalidar) {
                uint64_t subir = 0;
                for (unsigned a = 0; a < 16; a++) subir += v.tr.arr[a].tam;
                if (gastado + subir <= INVAL_PRESUPUESTO) {
                    aurora::gx::fifo::write_u8(0x48);
                    gastado += subir;
                    if (primera) v.est.inval++;
                } else if (primera) {
                    v.est.inval_saltadas++;
                    saltadas = true;
                }
            }
            un_trozo(p, n);
            aurora::gx::fifo::drain(); /* su hilo lee la RAM antes de la siguiente actualización */
        }
        if (saltadas) v.est.frames_inval_saltadas++;
    }
    if (primera) {
        Estadisticas& e = v.est;
        e.frames++, e.trozos += trozos, e.fines += fines, e.sin_fin += fines == 0;
        e.ordenes += v.tr.es.dec.n_ordenes - ord0, e.dibujos += v.tr.es.dec.n_dibujos - dib0, e.vertices += v.tr.es.dec.n_vertices - vtx0;
        e.frames_error += error;
        sumar(e.tr, st);
    }
}

/* RKO (07/11/26 08:16) — T7.19 (B): --estado-medir. Antes de reproducir el frame f: una copia del traductor (la tabla de ids se comparte: el
 * análisis no la toca). Después: analizar la FIFO del frame en la copia, con los mismos cortes que reproducir() con --entero (los BP
 * 0x52 de los prólogos no pasan por gxtrad), y comparar su estado con el del traductor que ha dibujado; tomar + guardar, y cargar +
 * restaurar en un traductor nuevo con el sumidero nulo (sin aurora). */
GxTrad g_sombra;
void medir_antes(Visor& v) {
    g_sombra = v.tr;
    g_sombra.sumidero = nullptr;
}
void medir_despues(Visor& v, uint32_t f) {
    static GxTrad nuevo;
    static uint8_t buf[ESTADO_GX_TAM];
    const DffFrame& fr = v.d.frames[f];
    Estadisticas& e = v.est;
    EstadoGx a, b;
    std::vector<uint32_t> cortes;
    {
        static GxDec tmp;
        tmp = g_sombra.es.dec;
        gxdec_run(&tmp, fr.fifo, fr.fifo_tam, prologo_visitar, &cortes);
    }
    int64_t t0 = reloj_ns();
    uint32_t ini = 0;
    for (const uint32_t c : cortes) gxtrad_analizar(&g_sombra, fr.fifo + ini, c - ini, &v.rp.mem), ini = c + 5u;
    gxtrad_analizar(&g_sombra, fr.fifo + ini, fr.fifo_tam - ini, &v.rp.mem);
    uint64_t dt = (uint64_t)(reloj_ns() - t0);
    e.m_analizar += dt, e.m_max_analizar = std::max(e.m_max_analizar, dt);
    estado_gx_tomar(&g_sombra.es, &a);
    t0 = reloj_ns();
    estado_gx_tomar(&v.tr.es, &b);
    estado_gx_guardar(&b, buf, sizeof buf);
    dt = (uint64_t)(reloj_ns() - t0);
    e.m_guardar += dt, e.m_max_guardar = std::max(e.m_max_guardar, dt);
    if (!estado_gx_igual(&a, &b) && e.m_distintos++ == 0) e.m_primero_distinto = f;
    gxtrad_iniciar(&nuevo, nullptr, nullptr);
    t0 = reloj_ns();
    if (estado_gx_cargar(&a, buf, sizeof buf) == ESTADO_GX_OK) estado_gx_restaurar(&nuevo, &a, &v.rp.mem);
    dt = (uint64_t)(reloj_ns() - t0);
    e.m_restaurar += dt, e.m_max_restaurar = std::max(e.m_max_restaurar, dt);
    gxtrad_cerrar(&nuevo);
    e.m_frames++;
}

/* --estado-guardar: el estado al terminar el frame f, a fichero */
bool guardar_estado(Visor& v) {
    static uint8_t buf[ESTADO_GX_TAM];
    EstadoGx e;
    const int64_t t0 = reloj_ns();
    estado_gx_tomar(&v.tr.es, &e);
    const uint32_t n = estado_gx_guardar(&e, buf, sizeof buf);
    v.est.ns_guardar = (uint64_t)(reloj_ns() - t0);
    FILE* o = std::fopen(v.op.guardar, "wb");
    if (o == nullptr || std::fwrite(buf, 1, n, o) != n || std::fclose(o) != 0) {
        std::fprintf(stderr, "dffview: no puedo escribir el estado en %s: %s\n", v.op.guardar, std::strerror(errno));
        return false;
    }
    std::fprintf(stderr, "dffview: estado de GX del final del frame %ld en %s (%u bytes)\n", v.op.guardar_n, v.op.guardar, n);
    return true;
}

/* --estado-cargar: traductor nuevo con el estado de FICH (final del frame N), la RAM del visor hasta el frame N, los frames N+1..N+K
 * analizados sin dibujar y el estado al que se llega, listo para reemitirlo en el primer frame de aurora */
bool cargar_estado(Visor& v) {
    std::vector<uint8_t> buf;
    {
        FILE* i = std::fopen(v.op.cargar, "rb");
        if (i == nullptr) {
            std::fprintf(stderr, "dffview: no puedo leer %s: %s\n", v.op.cargar, std::strerror(errno));
            return false;
        }
        uint8_t b[4096];
        size_t n;
        while ((n = std::fread(b, 1, sizeof b, i)) > 0) buf.insert(buf.end(), b, b + n);
        std::fclose(i);
    }
    EstadoGx e;
    int64_t t0 = reloj_ns();
    const int rc = estado_gx_cargar(&e, buf.data(), (uint32_t)buf.size());
    v.est.ns_cargar = (uint64_t)(reloj_ns() - t0);
    if (rc != ESTADO_GX_OK) {
        std::fprintf(stderr, "dffview: %s no es un estado de GX válido (%d)\n", v.op.cargar, rc);
        return false;
    }
    gxtrad_cerrar(&v.tr); /* traductor NUEVO: sin ids, versiones ni arrays de la preparación */
    gxtrad_iniciar(&v.tr, sumidero, nullptr);
    estado_gx_poner(&v.tr.es, &e);
    const uint32_t n0 = (uint32_t)v.op.cargar_n, k = (uint32_t)(v.op.resimular - v.op.dibujar_ultimos); /* los analizados */
    const uint8_t* p;
    uint32_t n;
    if (k == 0) dff_repro_frame_entero(&v.rp, n0, &p, &n); /* la RAM del final del frame N (el juego restaurado) */
    for (uint32_t f = n0 + 1; f <= n0 + k; f++) {
        dff_repro_frame_entero(&v.rp, f, &p, &n); /* la RAM del frame (el juego resimulado) y su FIFO */
        t0 = reloj_ns();
        const int r = gxtrad_analizar(&v.tr, p, n, &v.rp.mem);
        v.est.ns_resim += (uint64_t)(reloj_ns() - t0);
        v.est.n_resim++;
        if (r != GXDEC_OK) std::fprintf(stderr, "dffview: frame %u (resimulado): gxdec %d en +%u\n", f, r, v.tr.es.dec.err_pos);
    }
    estado_gx_tomar(&v.tr.es, &v.est_rest);
    v.desde = n0 + k + 1; /* con --dibujar-ultimos R, los R siguientes se dibujan sin capturar (no están en --lote) */
    v.restaurar_pendiente = true;
    std::fprintf(stderr, "dffview: estado de GX de %s (final del frame %u)%s; se presenta desde el frame %u\n", v.op.cargar, n0,
                 k ? (", frames resimulados sin dibujar: " + std::to_string(k)).c_str() : "", v.desde);
    return true;
}

/* el sumidero de aurora, contando los bytes de la reemisión */
uint32_t g_bytes_cuenta = 0;
void sumidero_cuenta(void* ud, const void* datos, uint32_t len) {
    g_bytes_cuenta += len;
    sumidero(ud, datos, len);
}

/* --estado-cargar: la reemisión del estado a aurora (dentro de un frame de aurora) */
void reemitir_estado(Visor& v) {
    const int64_t tr0 = reloj_ns();
    v.tr.sumidero = sumidero_cuenta;
    g_bytes_cuenta = 0;
    estado_gx_restaurar(&v.tr, &v.est_rest, &v.rp.mem);
    v.tr.sumidero = sumidero;
    v.est.ns_restaurar = (uint64_t)(reloj_ns() - tr0), v.est.bytes_restaurar = g_bytes_cuenta;
    if (v.ftxt != nullptr) gxdec_iniciar(&v.txt, &v.rp.mem), v.txt.r = v.est_rest.r;
    v.restaurar_pendiente = false;
}

void informe(const Visor& v, uint32_t presentados, uint32_t pasadas, double segundos) {
    const Estadisticas& e = v.est;
    std::printf("dffview %s: juego «%s», %u frames en el fichero; %u presentados (%u pasadas completas); del 2.º al último, %.2f s "
                "= %.2f fps\n",
                v.op.ruta, v.d.cab.juego, v.d.n_frames, presentados, pasadas, segundos,
                segundos > 0 ? (presentados - 1) / segundos : 0.0);
    std::printf("  primera pasada (%u frames, %s): %u trozos, %u órdenes, %u dibujos, %u vértices; copias de pantalla %u "
                "(frames sin ella %u)\n",
                e.frames, v.op.entero ? "frame entero" : "por trozos", e.trozos, e.ordenes, e.dibujos, e.vertices, e.fines,
                e.sin_fin);
    if (e.prologo) /* RKO (06/11/26 11:26) — T7.17 (B) */
        std::printf("  prólogo: %u frames del juego dentro de frames del fichero (DFF_BP52_PROLOGO), cada uno en su frame de aurora\n",
                    e.prologo);
    if (e.frames_error)
        std::printf("  errores de gxdec: %u frames; el primero, %d en el frame %u, +%u de la FIFO del frame (+%u del trozo, prof %u), "
                    "opcode %s%02x\n",
                    e.frames_error, e.err_rc, e.err_frame, e.err_pos, e.err_trozo_pos, e.err_prof, e.err_op < 0 ? "?" : "0x",
                    e.err_op < 0 ? 0u : (unsigned)e.err_op);
    else
        std::printf("  errores de gxdec: 0\n");
    /* RKO (05/11/26 20:10) — T7.14 (R): las INVAL_VTX de reproducir (por trozos) */
    if (!v.op.entero)
        std::printf("  INVAL_VTX por actualizaciones sobre arrays ya subidos: %u; saltadas por el presupuesto de 4 MiB: %u en %u frames%s\n",
                    e.inval, e.inval_saltadas, e.frames_inval_saltadas,
                    e.inval_saltadas ? " (esos frames pueden dibujar con vértices viejos; --entero no tiene el problema)" : "");
    std::printf("  gxtrad: LOAD_ARRAYBASE %u, LOAD_TEXOBJ %u, LOAD_TLUT %u, copias %u, XF reescritas %u, dibujos recortados %u y "
                "quitados %u, TLUT sin ranura %u, texturas fuera %u, LOD corregidos %u, %.1f MB hasheados\n",
                e.tr.arrays, e.tr.texobj, e.tr.tlut, e.tr.copias, e.tr.xf_reescritas, e.tr.dibujos_recortados,
                e.tr.dibujos_quitados, e.tr.tlut_sin_ranura, e.tr.tex_fuera, e.tr.lod_corregidos, e.tr.bytes_hash / 1e6);
    if (e.frames)
        std::printf("  coste medio por frame: traducir %.2f ms; frame entero (con aurora y sin el limitador) %.2f ms\n",
                    e.ns_cpu / 1e6 / e.frames, e.ns_frame / 1e6 / e.frames);
    /* RKO (07/11/26 08:16) — T7.19 (B) */
    if (v.op.guardar)
        std::printf("  estado de GX: guardado al final del frame %ld en %s (%u bytes; tomar + guardar %.1f µs)\n", v.op.guardar_n,
                    v.op.guardar, ESTADO_GX_TAM, e.ns_guardar / 1e3);
    if (v.op.cargar)
        std::printf("  estado de GX: cargado de %s (final del frame %ld; %.1f µs), %u frames resimulados sin dibujar (%.1f µs por frame), "
                    "reemitido %s (%.1f µs, %u bytes a aurora); presentado desde el frame %u\n",
                    v.op.cargar, v.op.cargar_n, e.ns_cargar / 1e3, e.n_resim, e.n_resim ? e.ns_resim / 1e3 / e.n_resim : 0.0,
                    v.op.en_frame ? "dentro del primer frame presentado" : "en un frame de aurora antes del primero presentado",
                    e.ns_restaurar / 1e3, e.bytes_restaurar, v.desde);
    if (e.m_frames)
        std::printf("  --estado-medir, %u frames: tomar + guardar %.1f µs (máx. %.1f), cargar + restaurar en un traductor nuevo %.1f µs "
                    "(máx. %.1f), analizar el frame %.1f µs (máx. %.1f; traducirlo, %.1f); estado del análisis distinto del del "
                    "dibujo en %u frames%s\n",
                    e.m_frames, e.m_guardar / 1e3 / e.m_frames, e.m_max_guardar / 1e3, e.m_restaurar / 1e3 / e.m_frames,
                    e.m_max_restaurar / 1e3, e.m_analizar / 1e3 / e.m_frames, e.m_max_analizar / 1e3,
                    e.frames ? e.ns_cpu / 1e3 / e.frames : 0.0, e.m_distintos,
                    e.m_distintos ? (" (el primero, " + std::to_string(e.m_primero_distinto) + ")").c_str() : "");
    ac::imprimir_avisos();
    if (v.op.capturas) std::printf("  capturas: %u escritas, %u perdidas\n", v.cap.ok, v.cap.mal);
    std::fflush(stdout);
}

} // namespace

int main(int argc, char** argv) {
    static Visor v; /* grande (GxTrad, Dff): fuera de la pila */
    Opciones& op = v.op;
    for (int a = 1; a < argc; a++) {
        const std::string s = argv[a];
        auto sig = [&](const char* nombre) -> const char* {
            if (a + 1 >= argc) {
                std::fprintf(stderr, "dffview: %s pide un valor\n", nombre);
                std::exit(2);
            }
            return argv[++a];
        };
        if (s == "--frame") op.frame_fijo = std::strtol(sig("--frame"), nullptr, 10);
        else if (s == "--frames") op.max_frames = std::strtol(sig("--frames"), nullptr, 10);
        else if (s == "--texto") op.texto = sig("--texto");
        else if (s == "--capturas") op.capturas = sig("--capturas");
        else if (s == "--cada") op.cada = std::strtol(sig("--cada"), nullptr, 10);
        else if (s == "--datos") op.datos = sig("--datos");
        else if (s == "--entero") op.entero = true;
        else if (s == "--sin-limite") op.sin_limite = true;
        else if (s == "--asincrono") op.asincrono = true;
        else if (s == "--detalle") op.detalle = true;
        else if (s == "--solo-borrado") op.solo_borrado = true;
        else if (s == "--volcar-texturas") op.volcar_texturas = true;
        else if (s == "--lote") op.lote = sig("--lote"); /* RKO (24/10/26 19:22) — T7.10 (B) */
        else if (s == "--oculta") op.oculta = true;
        else if (s == "--antiparpadeo") op.antiparpadeo = true; /* RKO (06/11/26 16:55) — T7.17 (B) */
        else if (s == "--escala") op.escala = std::strtof(sig("--escala"), nullptr);
        else if (s == "--aspecto") { /* RKO (03/12/26 01:20) — T9.11 (B) */
            const char* x = sig("--aspecto");
            char* fin = nullptr;
            const float w = std::strtof(x, &fin), hh = fin && *fin == ':' ? std::strtof(fin + 1, nullptr) : 0.f;
            if (!(w > 0.f && hh > 0.f) || w / hh < 4.f / 3.f - 1e-4f || w / hh > 16.f / 9.f + 1e-4f) {
                std::fprintf(stderr, "dffview: --aspecto %s: W:H entre 4:3 y 16:9 (p. ej. 16:9 o 960:544)\n", x);
                return 2;
            }
            op.aspecto = w / hh;
        }
        else if (s == "--reduccion") { /* RKO (06/11/26 21:11) — T7.18 (A) */
            const char* x = sig("--reduccion");
            if (!ac::leer_reduccion(x, op.modo.reduccion)) {
                std::fprintf(stderr, "dffview: --reduccion %s: caja o punto\n", x);
                return 2;
            }
        }
        else if (s == "--estado-guardar" || s == "--estado-cargar") { /* RKO (07/11/26 08:16) — T7.19 (B): N:FICH */
            const char* x = sig(s.c_str());
            char* fin = nullptr;
            const long n = std::strtol(x, &fin, 10);
            if (fin == x || *fin != ':' || fin[1] == 0 || n < 0) {
                std::fprintf(stderr, "dffview: %s N:FICHERO\n", s.c_str());
                return 2;
            }
            (s == "--estado-guardar" ? op.guardar_n : op.cargar_n) = n;
            (s == "--estado-guardar" ? op.guardar : op.cargar) = fin + 1;
        }
        else if (s == "--resimular") op.resimular = std::strtol(sig("--resimular"), nullptr, 10);
        else if (s == "--estado-medir") op.medir = true;
        else if (s == "--reemitir-en-frame") op.en_frame = true;
        else if (s == "--dibujar-ultimos") op.dibujar_ultimos = std::strtol(sig("--dibujar-ultimos"), nullptr, 10);
        else if (s == "--nativa") ac::leer_nativa("1", op.modo);
        else if (s == "--solo-nativa") ac::leer_nativa("solo", op.modo);
        else if (s == "--xf-inicio") { /* RKO (24/10/26 19:43) — T7.10 (B): DIR:W,W,… en hex (repetible) */
            const char* x = sig("--xf-inicio");
            char* fin = nullptr;
            const unsigned long dir = std::strtoul(x, &fin, 16);
            std::vector<uint32_t> w;
            while (fin && (*fin == ':' || *fin == ',')) w.push_back((uint32_t)std::strtoul(fin + 1, &fin, 16));
            if (w.empty() || w.size() > 16 || dir > 0xFFFF) {
                std::fprintf(stderr, "dffview: --xf-inicio DIR:W,W,… (hex, de 1 a 16 palabras)\n");
                return 2;
            }
            const uint32_t cab = (uint32_t)(w.size() - 1) << 16 | (uint32_t)dir;
            op.xf_inicio.push_back(0x10);
            for (int k = 24; k >= 0; k -= 8) op.xf_inicio.push_back((uint8_t)(cab >> k));
            for (const uint32_t p : w) for (int k = 24; k >= 0; k -= 8) op.xf_inicio.push_back((uint8_t)(p >> k));
        }
        else if (s == "--quitar-dibujos") { /* RKO (24/10/26 19:34) — T7.10 (B): A-B o A (repetible) */
            char* fin = nullptr;
            const char* x = sig("--quitar-dibujos");
            const unsigned long a = std::strtoul(x, &fin, 10);
            const unsigned long b = *fin == '-' ? std::strtoul(fin + 1, &fin, 10) : a;
            op.quitar.emplace_back((uint32_t)a, (uint32_t)b);
        }
        else if (s == "--forzar-bp") {
            const char* x = sig("--forzar-bp");
            char* fin = nullptr;
            const unsigned long reg = std::strtoul(x, &fin, 16);
            if (!fin || *fin != ':' || reg > 0xFF) {
                std::fprintf(stderr, "dffview: --forzar-bp RR:VVVVVV (hex)\n");
                return 2;
            }
            op.forzar_bp.emplace_back((uint8_t)reg, (uint32_t)std::strtoul(fin + 1, nullptr, 16) & 0xFFFFFFu);
        }
        else if (s == "-h" || s == "--ayuda") {
            uso(argv[0]);
            return 0;
        } else if (!s.empty() && s[0] != '-' && !op.ruta) op.ruta = argv[a];
        else {
            std::fprintf(stderr, "dffview: opción desconocida %s\n", argv[a]);
            uso(argv[0]);
            return 2;
        }
    }
    if (!op.ruta || op.cada < 1) {
        uso(argv[0]);
        return 2;
    }

    int rc = dff_abrir(&v.d, op.ruta);
    if (rc != DFF_OK) {
        std::fprintf(stderr, "dffview: %s\n", v.d.error);
        return 1;
    }
    if (v.d.n_frames == 0) {
        std::fprintf(stderr, "dffview: %s no tiene frames\n", op.ruta);
        return 1;
    }
    if (op.frame_fijo >= (long)v.d.n_frames) {
        std::fprintf(stderr, "dffview: --frame %ld: el fichero tiene %u frames\n", op.frame_fijo, v.d.n_frames);
        return 2;
    }
    /* RKO (07/11/26 08:16) — T7.19 (B) */
    if (op.cargar && (op.frame_fijo >= 0 || op.resimular < 0 || op.cargar_n + op.resimular + 1 >= (long)v.d.n_frames)) {
        std::fprintf(stderr, "dffview: --estado-cargar N:F no va con --frame, y N + K + 1 (K = --resimular) tiene que ser un frame del "
                             "fichero (%u frames)\n", v.d.n_frames);
        return 2;
    }
    if (op.dibujar_ultimos < 0 || op.dibujar_ultimos > op.resimular) {
        std::fprintf(stderr, "dffview: --dibujar-ultimos R va con --resimular K y R <= K\n");
        return 2;
    }
    if (op.resimular && !op.cargar) {
        std::fprintf(stderr, "dffview: --resimular va con --estado-cargar\n");
        return 2;
    }
    if (op.guardar && op.guardar_n >= (long)v.d.n_frames) {
        std::fprintf(stderr, "dffview: --estado-guardar %ld: el fichero tiene %u frames\n", op.guardar_n, v.d.n_frames);
        return 2;
    }
    /* RKO (24/10/26 19:22) — T7.10 (B): --lote = una pasada desde el frame 0 hasta el último de la lista, sin limitador,
     * capturando solo los de la lista */
    if (op.lote) {
        if (!op.capturas || op.frame_fijo >= 0) {
            std::fprintf(stderr, "dffview: --lote necesita --capturas y no va con --frame\n");
            return 2;
        }
        if (!expandir_lote(op.lote, v.d.n_frames, v.lote, v.lote_ultimo)) {
            std::fprintf(stderr, "dffview: --lote %s mal escrito o fuera del fichero (%u frames)\n", op.lote, v.d.n_frames);
            return 2;
        }
        op.max_frames = (long)v.lote_ultimo + 1;
        op.sin_limite = true;
    }
    if (op.escala < 0.f) op.escala = op.lote || op.oculta ? 1.f : 0.f;
    {
        const char* b = std::strrchr(op.ruta, '/');
        v.cap.base = b ? b + 1 : op.ruta;
        const size_t punto = v.cap.base.rfind('.');
        if (punto != std::string::npos && punto > 0) v.cap.base.resize(punto);
        v.cap.prog = "dffview", v.cap.dir = op.capturas;
        v.cap.modo = op.modo; /* RKO (06/11/26 21:11) — T7.18 (A) */
    }
    std::fprintf(stderr, "dffview: %s: juego «%s», versión %u, %u frames, %u actualizaciones\n", op.ruta, v.d.cab.juego,
                 v.d.cab.version, v.d.n_frames, v.d.n_acts);
    if (dff_repro_iniciar(&v.rp, &v.d, 1) != DFF_OK) {
        std::fprintf(stderr, "dffview: sin memoria para la RAM del visor\n");
        return 1;
    }
    v.rp.texturas_antes = 1; /* Dolphin graba las texturas DESPUÉS del dibujo que las usa (dff.h, texturas_antes) */
    v.hecho.assign(v.d.n_frames, 0);
    v.inicial = op.frame_fijo > 0 ? (uint32_t)op.frame_fijo : 0;
    gxtrad_iniciar(&v.tr, sumidero, nullptr);
    if (preparar_inicio(v) != GXDEC_OK) return 1;
    if (op.cargar && !cargar_estado(v)) return 1; /* RKO (07/11/26 08:16) — T7.19 (B) */
    if (op.lote && v.desde > 0) { /* RKO (07/11/26 08:16) — T7.19 (B): con --estado-cargar, la pasada empieza en v.desde */
        for (uint32_t f = 0; f < v.desde; f++)
            if (v.lote[f]) {
                std::fprintf(stderr, "dffview: --lote pide el frame %u, anterior al primero que se presenta (%u)\n", f, v.desde);
                return 2;
            }
        op.max_frames = (long)v.lote_ultimo + 1 - (long)v.desde;
    }
    /* RKO (06/11/26 21:11) — T7.18 (A): pendiente de T7.17. Por trozos, un prólogo junta en un frame de aurora todos sus frames del
     * juego: con 16 frames de combate desborda el «storage» de 8 MiB de aurora y aborta sin mensaje. Se avisa y se pide --entero (cada
     * frame del prólogo en su frame de aurora, como en directo). Con --frame N > 0 el frame 0 no se dibuja: no hace falta. */
    if (v.prologo_f0 && !op.entero && !op.solo_borrado && v.inicial == 0 && v.desde == 0) {
        std::fprintf(stderr,
                     "dffview: %s: el frame 0 lleva un prólogo de %u frames del juego (SCON4_GXFIFO_DFF_PREVIO); por trozos irían todos a "
                     "un frame de aurora, que desborda su «storage» de 8 MiB (abort). Usa --entero (lo equivalente al directo)\n",
                     op.ruta, v.prologo_f0);
        return 2;
    }
    if (v.prologo_f0)
        std::fprintf(stderr, "dffview: el frame 0 lleva un prólogo de %u frames del juego (SCON4_GXFIFO_DFF_PREVIO)\n", v.prologo_f0);
    if (op.texto) {
        v.ftxt = std::fopen(op.texto, "w");
        if (!v.ftxt) {
            std::fprintf(stderr, "dffview: no puedo escribir %s: %s\n", op.texto, std::strerror(errno));
            return 1;
        }
    }
    if (op.capturas && !SDL_CreateDirectory(op.capturas)) {
        std::fprintf(stderr, "dffview: no puedo crear %s: %s\n", op.capturas, SDL_GetError());
        return 1;
    }

    /* RKO (05/11/26 14:36) — T7.13 (B): carpeta de datos (por defecto <carpeta del ejecutable>/dffview-datos, dentro de build/),
     * aurora, --escala y --oculta: aurora_comun.cpp (lo que antes estaba aquí, igual) */
    ac::Arranque arr;
    arr.prog = "dffview", arr.app = "dffview", arr.datos = op.datos, arr.datos_defecto = "dffview-datos";
    arr.oculta = op.oculta, arr.escala = op.escala, arr.volcar_texturas = op.volcar_texturas;
    /* RKO (03/12/26 01:20) — T9.11 (B): --aspecto: el EFB físico y la captura canónica, como ventana_aurora.cpp con el 16:9 desde el arranque */
    if (op.aspecto > 0.f) arr.aspecto = op.aspecto, ac::ancho_captura((uint32_t)std::lround(480.f * op.aspecto));
    if (!ac::iniciar(arr)) return 1;
    float k_ancho = 1.f;
    if (op.aspecto > 0.f) {
        uint32_t fw = 0, fh = 0;
        ac::efb_actual(fw, fh);
        if (fw && fh) k_ancho = (float)ac::CAP_ANCHO / (float)ac::CAP_ALTO * (float)fh / (float)fw;
        std::fprintf(stderr, "dffview: aspecto %.4f: EFB físico %u×%u, k = %.6f, captura canónica %u×480\n", op.aspecto, fw, fh, k_ancho,
                     ac::ancho_captura());
    }
    if (op.capturas) v.cap.describir(); /* RKO (06/11/26 21:11) — T7.18 (A) */

    /* RKO (07/11/26 08:22) — T7.19 (B): --estado-cargar: la reemisión en un frame de aurora propio, antes del primero que se presenta (ver la
     * cabecera); sin captura y sin contar */
    if (v.restaurar_pendiente && !op.en_frame) {
        for (int i = 0; !empezar_frame(op.oculta); i++) {
            if (i == 500) {
                std::fprintf(stderr, "dffview: no se puede empezar el frame de aurora de la reemisión\n");
                return 1;
            }
            actualizar(op.oculta);
            dormir_ms(10);
        }
        reemitir_estado(v);
        aurora_end_frame();
    }
    uint32_t f = v.desde ? v.desde : v.inicial, presentados = 0, pasadas = 0;
    bool inicio_pendiente = true, pausa = false, paso = false, salir = false;
    ac::Limitador lim;
    int64_t t_ini = 0; /* fin del primer frame presentado: el ritmo se mide sin el arranque (pipelines, primera subida) */
    while (!salir) {
        for (const AuroraEvent* ev = actualizar(op.oculta); ev && ev->type != AURORA_NONE; ++ev) {
            if (ev->type == AURORA_EXIT) salir = true;
            else if (ev->type == AURORA_SDL_EVENT && ev->sdl.type == SDL_EVENT_KEY_DOWN) {
                const SDL_Keycode k = ev->sdl.key.key;
                if (k == SDLK_ESCAPE || k == SDLK_Q) salir = true;
                else if (k == SDLK_SPACE) pausa = !pausa, lim.reanclar();
                else if (k == SDLK_RIGHT && pausa) paso = true;
            }
        }
        if (salir) break;
        if (pausa && !paso) {
            v.cap.sondear(false);
            dormir_ms(10);
            continue;
        }
        paso = false;
        const int64_t tb = reloj_ns();
        if (!empezar_frame(op.oculta)) { /* minimizada o sin superficie */
            dormir_ms(10);
            continue;
        }
        const int64_t t0 = reloj_ns();
        if (!op.asincrono && presentados == 0) {
            aurora_sub(0x0042); /* GX_AURORA_SET_DRAWS_BLOCKING: estado de aurora (g_gxState), persiste entre frames */
            aurora::gx::fifo::write_u8(1);
        }
        if (op.antiparpadeo && presentados == 0) ac::filtro_copias(true); /* RKO (06/11/26 16:55) — T7.17 (B): persiste */
        if (v.restaurar_pendiente) { /* RKO (07/11/26 08:22) — T7.19 (B): --reemitir-en-frame: el estado entero, antes de la primera FIFO */
            reemitir_estado(v);
        } else if (inicio_pendiente || op.frame_fijo >= 0) {
            emitir_inicio(v);
        }
        /* RKO (24/10/26 19:43) — T7.10 (B): --xf-inicio, al empezar cada frame (antes de su FIFO) */
        if (!op.xf_inicio.empty()) gxtrad_frame(&v.tr, op.xf_inicio.data(), (uint32_t)op.xf_inicio.size(), &v.rp.mem);
        inicio_pendiente = false;
        const bool primera = !v.hecho[f];
        if (op.aspecto > 0.f) { /* RKO (03/12/26 01:20) — T9.11 (B): como ventana_aurora.cpp, antes de cada frame */
            gxtrad_ancho(&v.tr, 1, k_ancho);
            gxtrad_marcador(&v.tr, 0);
        }
        if (op.solo_borrado) { /* diagnóstico de las capturas: solo el color de borrado (magenta), aurora lo aplica al
                                * empezar el frame siguiente */
            aurora::gx::fifo::write_u8(0x61);
            aurora::gx::fifo::write_u32((0x4Fu << 24) | 0xFFFFu); /* alfa 0xFF, rojo 0xFF */
            aurora::gx::fifo::write_u8(0x61);
            aurora::gx::fifo::write_u32((0x50u << 24) | 0x00FFu); /* verde 0, azul 0xFF */
        } else {
            const bool medir = op.medir && primera && op.entero; /* RKO (07/11/26 08:16) — T7.19 (B) */
            if (medir) medir_antes(v);
            reproducir(v, f, primera);
            if (medir) medir_despues(v, f);
            if (op.guardar && primera && (long)f == op.guardar_n && !guardar_estado(v)) return 1;
        }
        const int64_t t1 = reloj_ns();
        if (primera && op.capturas && (op.lote ? v.lote[f] != 0 : (f - v.inicial) % (uint32_t)op.cada == 0)) {
            v.cap.pedir(f, presentados);
        }
        aurora_end_frame();
        const int64_t t2 = reloj_ns();
        if (primera) v.est.ns_frame += (uint64_t)(t2 - t0);
        if (op.detalle)
        {
            const AuroraStats* as = aurora_get_stats(); /* del último frame que ha terminado de grabar el render */
            std::fprintf(stderr,
                         "dffview: frame %u: begin_frame %.2f ms, FIFO %.2f ms, end_frame %.2f ms; aurora: %u dibujos (%u "
                         "fusionados), pipelines %u creados y %u en cola, %u B de vértices, %u B de texturas subidas\n",
                         f, (t0 - tb) / 1e6, (t1 - t0) / 1e6, (t2 - t1) / 1e6, as->drawCallCount, as->mergedDrawCallCount,
                         as->createdPipelines, as->queuedPipelines, as->lastVertSize, as->lastTextureUploadSize);
        }
        v.hecho[f] = 1;
        if (presentados++ == 0) t_ini = reloj_ns();
        v.cap.sondear(false);
        if (!op.sin_limite) lim.esperar();
        if (op.max_frames > 0 && presentados >= (uint32_t)op.max_frames) break;
        if (op.frame_fijo < 0) {
            if (++f == v.d.n_frames) {
                f = 0, pasadas++;
                inicio_pendiente = true; /* registro y TLUT del frame 0; dff_repro_frame rehace la RAM */
            }
        } else {
            pasadas++;
        }
    }
    const double segundos = presentados > 1 ? (reloj_ns() - t_ini) / 1e9 : 0.0;
    /* capturas que faltan: frames vacíos hasta que lleguen (como mucho 2 s) */
    for (int i = 0; i < 120 && !v.cap.pendientes.empty(); i++) {
        actualizar(op.oculta);
        if (empezar_frame(op.oculta)) aurora_end_frame();
        v.cap.sondear(false);
        dormir_ms(16);
    }
    v.cap.sondear(true);
    if (v.ftxt) std::fclose(v.ftxt);
    informe(v, presentados, pasadas, segundos);
    aurora_shutdown();
    gxtrad_cerrar(&v.tr);
    dff_repro_cerrar(&v.rp);
    dff_cerrar(&v.d);
    return v.est.frames_error ? 3 : 0;
}
