/* RKO (11/11/26 14:17) — T7.20 (B): el ritmo con vsync atado a los vblank del monitor (vblank.h: las ranuras y las fuentes).
 *
 * POR QUÉ ASÍ (medido y leído en T7.20; borrador en build/t720/b/borrador.md):
 *  - aurora con vsync = true elige FifoRelaxed si la superficie lo tiene y si no Fifo (webgpu/gpu.cpp, select_present_mode); en
 *    RADV/Wayland, Fifo. Presenta el HILO DE RENDER de aurora (aurora.cpp end_frame → gfx::end_frame encola el trabajo: adquirir la
 *    imagen, dibujar, Submit, Present); el hilo principal solo espera en aurora_end_frame al drain de la FIFO de GX y en el
 *    begin_frame siguiente a una de las 2 ranuras de frame (frame.hpp, FrameSlotCount = 2). Hyprland 0.56 tiene wp_fifo_v1 y
 *    commit-timing: con ellos Mesa no bloquea en vkQueuePresentKHR y el freno llega cuando se acaban las imágenes (4 en Wayland
 *    sin la extensión de modos) y luego las 2 ranuras de aurora. Si el FIFO fuera el reloj, el hilo principal solo se frenaría con
 *    la cola llena: ~3-4 frames encolados, 50-65 ms de latencia en un juego de lucha. Por eso el FIFO NO marca el ritmo: lo marca
 *    el limitador (como sin vsync) y el FIFO solo garantiza que cada imagen presentada se ve entera y ninguna se pierde.
 *  - Pero dos relojes casi iguales no bastan: el modo de 59,94 Hz de DP-3 es de 148 352 kHz / (2200 × 1125) = 59,940202 Hz nominal
 *    (+2,4 ppm sobre 60000/1001) y el cristal de la tarjeta frente a CLOCK_MONOTONIC va a −9/−11 ppm (medido en el modo de 99,65 Hz:
 *    99,64944-99,64929 frente a 99,650350 nominal, 20-120 s); el monitor real iría a ≈ 59,9396 Hz, ≈ −7 ppm frente al limitador: con
 *    el limitador libre, la fase entre el instante de presentar y el vblank da una vuelta cada ≈ 35-41 min, y en cada cruce (más el
 *    temblor del despertar) FIFO encola un frame más (latencia que ya no se va) o el monitor repite uno. Sin ver el vblank no hay
 *    forma de saber dónde está la fase.
 *  - Así que el limitador se ATA al vblank: lee el último vblank del CRTC del monitor (DRM_IOCTL_CRTC_GET_SEQUENCE: número y
 *    instante en ns del primer píxel, unos µs, sin ser maestro ni cambiar nada) y presenta cada copia en D(n) = V(n) − margen. Con la
 *    cola de FIFO vacía, cada copia entra en su refresco: ni repetidos ni saltados, y la latencia es la de mailbox o menor (margen +
 *    un refresco). El juego va al ritmo real del monitor (≈ −7 ppm: 0,025 s por hora), y eso es «reanclar» continuo en vez de desfase.
 *  - El margen (SCON4_VENTANA_VSYNC_MARGEN, 5 ms por defecto): lo que tarda la copia, desde que se despierta, en estar lista para
 *    que Hyprland la tome: aurora_end_frame (drain, ~0,3 ms), el hilo de render (adquirir, codificar, Submit, Present: < 1 ms) y la
 *    GPU (1-2 ms a 1080p); Hyprland compone al llegar el vblank. Se ajusta en la sesión con el usuario (no se puede medir sin
 *    ventana). Tolerancia: hasta margen/4 tarde todavía cuenta como a tiempo. Más allá se da la ranura por perdida y el reloj se
 *    corre: si en realidad entraba, el monitor repite un frame (un tirón); si no se corriera y no entrara, FIFO encolaría uno y la
 *    latencia subiría un refresco para siempre. Mejor equivocarse por el lado del tirón. Con el juego a tiempo (coste por frame <
 *    16,7 ms − margen) no llega tarde nunca: solo en los tirones de compilación y en las cargas largas.
 * Sin DRM (otro sistema, sin permiso en /dev/dri/cardN, el conector no está): ranuras del reloj (VB_RELOJ), con su deriva.
 * Solo Linux (ioctl de DRM, CLOCK_MONOTONIC); nada de esto llega al juego (ADR 005, ventana.md §6). */
#define _GNU_SOURCE
#include "vblank.h"

#include <errno.h>
#include <fcntl.h>
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <unistd.h>
#if defined(__linux__)
#include <drm/drm.h>
#include <drm/drm_mode.h>
#include <sys/ioctl.h>
#define VB_CON_DRM 1
#endif

#define PRE "scon4: vsync: "
#define PERIODO_CONSOLA (1001e9 / 60000.0) /* ns */
#define MAX_SALTO 2                        /* más ranuras de retraso: reanclar (como el limitador sin vsync, > 2 periodos) */

/* ------------------------------------------------------------------ núcleo ---- */
static int64_t vb_v(int64_t n, int64_t seq, int64_t t_seq, double p) { return t_seq + (int64_t)llround((double)(n - seq) * p); }

void vb_decidir(VbEstado* e, uint32_t retrace, int64_t ahora, int64_t seq, int64_t t_seq, double p, VbDecision* d) {
    int64_t n;
    memset(d, 0, sizeof *d);
    e->frames++;
    if (e->anclado && (int32_t)(retrace - e->r_ult) >= 0) {
        int64_t salto = 0, dn;
        n = e->n0 + (int64_t)(uint32_t)(retrace - e->r0);
        if (retrace - e->r_ult > 1) e->huecos += retrace - e->r_ult - 1;
        if (n <= e->n_ult) { /* otra copia en el mismo retrace (o un retrace que no avanza): su propia ranura */
            salto = e->n_ult + 1 - n;
            n = e->n_ult + 1;
            e->mismo++;
        }
        dn = vb_v(n, seq, t_seq, p) - e->margen;
        if (ahora > dn + e->tol) { /* tarde: la primera ranura que aún alcanza */
            const int64_t j = (int64_t)ceil((double)(ahora - e->tol - dn) / p);
            if (salto + j > MAX_SALTO) goto anclar;
            salto += j, n += j;
            e->tarde++;
        }
        e->saltos += (uint64_t)salto;
        e->n0 = n - (int64_t)(uint32_t)(retrace - e->r0);
        e->n_ult = n, e->r_ult = retrace;
        d->vblank = vb_v(n, seq, t_seq, p);
        d->objetivo = d->vblank - e->margen;
        d->ranura = n - e->n_primera;
        d->salto = (int32_t)salto;
        return;
    }
anclar:
    /* la primera ranura cuyo instante (más la tolerancia) aún no ha pasado */
    n = seq + 1;
    {
        const int64_t dn = vb_v(n, seq, t_seq, p) - e->margen;
        if (ahora > dn + e->tol) n += (int64_t)ceil((double)(ahora - e->tol - dn) / p);
    }
    if (e->anclado && n <= e->n_ult) n = e->n_ult + 1;
    if (!e->anclado) e->n_primera = n;
    else e->reanclas++;
    e->anclado = 1;
    e->r0 = e->r_ult = retrace;
    e->n0 = e->n_ult = n;
    d->vblank = vb_v(n, seq, t_seq, p);
    d->objetivo = d->vblank - e->margen;
    d->ranura = n - e->n_primera;
    d->reancla = 1;
}

/* ------------------------------------------------------------------ fuentes ---- */
static struct {
    VbFuente fuente;
    VbEstado e;
    char conector[64];
    int fd, carta;
    uint32_t crtc;
    double p_nominal, p;      /* ns: del modo del CRTC y el medido */
    int64_t seq_ref, t_ref;   /* muestra de referencia para medir el periodo */
    int64_t seq, t_seq;       /* el último vblank leído (DRM) */
    int hay_muestra, avisos;
    uint64_t fallos, inactivo;
    int64_t t0;               /* reloj: origen de las ranuras sintéticas */
} g = {.fd = -1};

#ifdef VB_CON_DRM
static const char* tipo_conector(uint32_t t) {
    switch (t) { /* los nombres de DRM (drm_connector_enum_list), que son los de Hyprland/Aquamarine */
    case DRM_MODE_CONNECTOR_VGA: return "VGA";
    case DRM_MODE_CONNECTOR_DVII: return "DVI-I";
    case DRM_MODE_CONNECTOR_DVID: return "DVI-D";
    case DRM_MODE_CONNECTOR_DVIA: return "DVI-A";
    case DRM_MODE_CONNECTOR_DisplayPort: return "DP";
    case DRM_MODE_CONNECTOR_HDMIA: return "HDMI-A";
    case DRM_MODE_CONNECTOR_HDMIB: return "HDMI-B";
    case DRM_MODE_CONNECTOR_LVDS: return "LVDS";
    case DRM_MODE_CONNECTOR_eDP: return "eDP";
    case DRM_MODE_CONNECTOR_VIRTUAL: return "Virtual";
    case DRM_MODE_CONNECTOR_DSI: return "DSI";
    case DRM_MODE_CONNECTOR_DPI: return "DPI";
    case DRM_MODE_CONNECTOR_WRITEBACK: return "Writeback";
    case DRM_MODE_CONNECTOR_USB: return "USB";
    default: return "Unknown";
    }
}

/* Busca el conector en /dev/dri/card0..15 y su CRTC (conector → codificador → CRTC) y el modo del CRTC. Solo consultas: no somos
 * maestros (si al abrir no hubiera maestro y lo fuéramos, se suelta). 0 = bien. */
static int abrir_drm(const char* conector) {
    for (int c = 0; c < 16; c++) {
        char ruta[32];
        struct drm_mode_card_res r;
        uint32_t con[64];
        int fd;
        snprintf(ruta, sizeof ruta, "/dev/dri/card%d", c);
        /* RKO (11/11/26 17:25) — T7.20 (R): en solo lectura (antes O_RDWR): estas consultas y CRTC_GET_SEQUENCE no piden escribir */
        if ((fd = open(ruta, O_RDONLY | O_CLOEXEC)) < 0) continue;
        (void)ioctl(fd, DRM_IOCTL_DROP_MASTER, 0); /* nunca maestros (solo puede pasar sin compositor) */
        memset(&r, 0, sizeof r);
        if (ioctl(fd, DRM_IOCTL_MODE_GETRESOURCES, &r) != 0 || r.count_connectors == 0 || r.count_connectors > 64) {
            close(fd);
            continue;
        }
        {
            const uint32_t nc = r.count_connectors;
            memset(&r, 0, sizeof r);
            r.count_connectors = nc;
            r.connector_id_ptr = (uintptr_t)con;
            if (ioctl(fd, DRM_IOCTL_MODE_GETRESOURCES, &r) != 0) {
                close(fd);
                continue;
            }
            if (r.count_connectors > nc) r.count_connectors = nc;
        }
        for (uint32_t i = 0; i < r.count_connectors; i++) {
            struct drm_mode_get_connector k;
            struct drm_mode_get_encoder e;
            struct drm_mode_crtc m;
            char nom[64];
            memset(&k, 0, sizeof k);
            k.connector_id = con[i];
            if (ioctl(fd, DRM_IOCTL_MODE_GETCONNECTOR, &k) != 0) continue;
            snprintf(nom, sizeof nom, "%s-%u", tipo_conector(k.connector_type), k.connector_type_id);
            if (strcmp(nom, conector) != 0) continue;
            if (!k.encoder_id) {
                fprintf(stderr, PRE "%s (card%d) no tiene codificador: ¿apagado?\n", conector, c);
                break;
            }
            memset(&e, 0, sizeof e);
            e.encoder_id = k.encoder_id;
            if (ioctl(fd, DRM_IOCTL_MODE_GETENCODER, &e) != 0 || !e.crtc_id) break;
            memset(&m, 0, sizeof m);
            m.crtc_id = e.crtc_id;
            if (ioctl(fd, DRM_IOCTL_MODE_GETCRTC, &m) != 0 || !m.mode_valid || !m.mode.clock || !m.mode.htotal || !m.mode.vtotal) break;
            g.fd = fd, g.carta = c, g.crtc = e.crtc_id;
            g.p_nominal = (double)m.mode.htotal * m.mode.vtotal * 1e6 / m.mode.clock;
            return 0;
        }
        close(fd);
    }
    return -1;
}

/* el último vblank del CRTC: 1 si hay muestra (y el CRTC está activo) */
static int leer_vblank(int64_t* seq, int64_t* t) {
    struct drm_crtc_get_sequence s;
    memset(&s, 0, sizeof s);
    s.crtc_id = g.crtc;
    if (ioctl(g.fd, DRM_IOCTL_CRTC_GET_SEQUENCE, &s) != 0) {
        g.fallos++;
        return 0;
    }
    if (!s.active) {
        g.inactivo++;
        return 0;
    }
    *seq = (int64_t)s.sequence, *t = (int64_t)s.sequence_ns;
    return 1;
}
#endif

VbFuente vb_iniciar(VbFuente quiero, const char* conector, int64_t margen_ns) {
    memset(&g.e, 0, sizeof g.e);
    g.e.margen = margen_ns, g.e.tol = margen_ns / 4;
    g.fuente = VB_RELOJ;
    g.p = PERIODO_CONSOLA;
    snprintf(g.conector, sizeof g.conector, "%s", conector ? conector : "");
#ifdef VB_CON_DRM
    if (quiero == VB_DRM) {
        int64_t s, t;
        if (!conector || !*conector) fprintf(stderr, PRE "sin conector para leer el vblank: ranuras del reloj\n");
        else if (abrir_drm(conector) != 0)
            fprintf(stderr, PRE "no encuentro %s en /dev/dri/card* (o no tengo permiso): ranuras del reloj (con su deriva)\n", conector);
        else if (!leer_vblank(&s, &t)) {
            fprintf(stderr, PRE "el CRTC de %s no da vblank (%s): ranuras del reloj\n", conector, strerror(errno));
            close(g.fd), g.fd = -1;
        } else {
            g.fuente = VB_DRM;
            g.p = g.p_nominal;
            g.seq = g.seq_ref = s, g.t_seq = g.t_ref = t, g.hay_muestra = 1;
        }
    }
#else
    (void)conector;
    if (quiero == VB_DRM) fprintf(stderr, PRE "sin DRM en este sistema: ranuras del reloj\n");
#endif
    if (g.fuente == VB_DRM)
        fprintf(stderr, PRE "ranuras por el vblank de %s (card%d, CRTC %u; modo de %.6f Hz), presentar %.1f ms antes del vblank\n",
                g.conector, g.carta, (unsigned)g.crtc, 1e9 / g.p_nominal, margen_ns / 1e6);
    else
        fprintf(stderr, PRE "ranuras por el reloj a 59,9401 Hz (sin ver el vblank), presentar %.1f ms antes de cada una\n", margen_ns / 1e6);
    if (g.fuente == VB_DRM && fabs(g.p_nominal / PERIODO_CONSOLA - 1) > 0.005)
        fprintf(stderr, PRE "¡%s va a %.3f Hz, no a 59,94! Una copia por vblank: el juego irá a %.3f frames/s (solo para pruebas)\n",
                g.conector, 1e9 / g.p_nominal, 1e9 / g.p_nominal);
    return g.fuente;
}

VbFuente vb_fuente(void) { return g.fuente; }
double vb_periodo(void) { return g.fuente == VB_DRM ? g.p : 0; }

void vb_limite(uint32_t retrace, int64_t ahora, VbDecision* d) {
    int64_t seq, t;
    if (g.fuente == VB_NINGUNA) {
        memset(d, 0, sizeof *d);
        return;
    }
#ifdef VB_CON_DRM
    if (g.fuente == VB_DRM) {
        if (leer_vblank(&seq, &t)) {
            /* el periodo medido: desde la referencia, con al menos 300 vblanks (5 s) de base; un salto de más del 0,5 % es otro modo */
            if (seq < g.seq || seq - g.seq_ref < 0) g.seq_ref = seq, g.t_ref = t;
            else if (seq - g.seq_ref >= 300) {
                const double pm = (double)(t - g.t_ref) / (double)(seq - g.seq_ref);
                if (fabs(pm / g.p - 1) > 0.005) {
                    if (g.avisos++ < 3) fprintf(stderr, PRE "%s ha cambiado de periodo: %.1f → %.1f µs\n", g.conector, g.p / 1e3, pm / 1e3);
                    g.seq_ref = seq, g.t_ref = t;
                }
                g.p = pm;
            }
            g.seq = seq, g.t_seq = t;
        } /* si no, se sigue con la última muestra: V(n) se extrapola con el periodo */
        vb_decidir(&g.e, retrace, ahora, g.seq, g.t_seq, g.p, d);
        return;
    }
#endif
    /* reloj: ranuras sintéticas desde el primer frame */
    if (!g.t0) g.t0 = ahora;
    seq = (int64_t)floor((double)(ahora - g.t0) / PERIODO_CONSOLA);
    t = g.t0 + (int64_t)llround((double)seq * PERIODO_CONSOLA);
    vb_decidir(&g.e, retrace, ahora, seq, t, PERIODO_CONSOLA, d);
}

void vb_informe(void) {
    const VbEstado* e = &g.e;
    if (g.fuente == VB_NINGUNA) return;
    if (g.fuente == VB_DRM)
        fprintf(stderr, "  vsync: vblank de %s (CRTC %u): periodo medido %.3f µs = %.6f Hz (%+.1f ppm frente a 59,9401; modo %.6f Hz)%s",
                g.conector, (unsigned)g.crtc, g.p / 1e3, 1e9 / g.p, (PERIODO_CONSOLA / g.p - 1) * 1e6, 1e9 / g.p_nominal,
                g.fallos || g.inactivo ? "" : "\n");
    else
        fprintf(stderr, "  vsync: ranuras del reloj (sin vblank)\n");
    if (g.fuente == VB_DRM && (g.fallos || g.inactivo))
        fprintf(stderr, "; lecturas fallidas %llu, CRTC inactivo %llu\n", (unsigned long long)g.fallos, (unsigned long long)g.inactivo);
    fprintf(stderr,
            "  vsync: margen %.1f ms; %llu frames: %llu copias de más en el mismo retrace, %llu tarde (%llu ranuras corridas en total), "
            "%llu ranuras sin copia (cargas), %llu reanclajes\n",
            e->margen / 1e6, (unsigned long long)e->frames, (unsigned long long)e->mismo, (unsigned long long)e->tarde,
            (unsigned long long)e->saltos, (unsigned long long)e->huecos, (unsigned long long)e->reanclas);
}

void vb_cerrar(void) {
    if (g.fd >= 0) close(g.fd);
    g.fd = -1;
    g.fuente = VB_NINGUNA;
}
