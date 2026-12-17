/* RKO (08/12/26 15:57) — T9.16a (B): lo que aplican las opciones del menú de la Vita (vita_opciones.h): «sonido reducido» (au_sonido_reducido) y la imagen (el EFB de
 * gxgl con gxgl_cambiar_tam y el 16:9/marcador de gxestado). Solo donde hay gxgl (GXGL_SS: la Vita, o la prueba del PC con -DGXGL_SS -DVO_CON_GXGL). */
#include "vita_opciones.h"

#include <stdio.h>

#include "audio/salida.h"
#include "entreno.h"

void vo_imagen_en_uso(int ss_efectivo);     /* vita_opciones.c */
void vo_avisar(const char* txt);

void vo_sonido_aplicar(void) { au_sonido_reducido(eo_opciones()->reducido ? 1 : 0); }

/* RKO (08/12/26 16:04) — T9.16a (B): las cuentas (vita_opciones.h, vo_diag) */
static VoDiag diag;
const VoDiag* vo_diag(void) { return &diag; }

#if defined(__vita__) || defined(VO_CON_GXGL)
#include "gxestado.h"
#include "gxgl.h"
#ifdef __vita__
#include <psp2/kernel/processmgr.h>
#include <vitaGL.h>
static uint32_t vram_kib(void) { return (uint32_t)(vglMemFree(VGL_MEM_VRAM) / 1024u); }
static uint64_t ahora_us(void) { return (uint64_t)sceKernelGetProcessTimeWide(); }
#else
static uint32_t vram_kib(void) { return 0; }
static uint64_t ahora_us(void) { return 0; }
#endif

int vo_imagen_aplicar(struct GxGl* g, struct GxEstado* es) {
    VoImagen im;
    char txt[200];
    int rc;
    vo_imagen_tam(&im);
    if (g->ss_ancho == im.ancho && g->ss_alto == im.alto && g->cfg.ss == (uint8_t)im.ss && g->cfg.ancho169 == (uint8_t)im.ancho169 &&
        es->ancho == (uint8_t)im.ancho169 && es->ancho_estirar == (uint8_t)im.marcador) {
        vo_imagen_en_uso((int)g->ss); /* R7: también si el ss=2 del arranque cayó a 1 (gxgl_iniciar) */
        return 0;
    }
    if (g->ss_ancho != im.ancho || g->ss_alto != im.alto || g->cfg.ss != (uint8_t)im.ss || g->cfg.ancho169 != (uint8_t)im.ancho169) {
        const uint64_t t0 = ahora_us();
        diag.vram_antes_kib = vram_kib();
        rc = gxgl_cambiar_tam(g, im.ancho, im.alto, im.esc_x, im.esc_y, im.ancho169, (unsigned)im.ss);
        diag.vram_despues_kib = vram_kib(), diag.us_ultimo = (uint32_t)(ahora_us() - t0);
        if (rc == 0) diag.aplicados++;
        else diag.fallidos++;
        if (rc != 0) {
            snprintf(txt, sizeof txt, rc == -2 ? "imagen %ux%u ss=%d: no cabe en la VRAM ahora; se aplicará al volver a lanzar el port"
                                               : "imagen %ux%u ss=%d: error de GL; se aplicará al volver a lanzar el port",
                     (unsigned)im.ancho, (unsigned)im.alto, im.ss);
            vo_avisar(txt);
            return -1;
        }
        if (g->ss_aviso[0]) vo_avisar(g->ss_aviso); /* ss=2 pedido y no cabe: va con ss=1 */
    }
    gxestado_ancho(es, im.ancho169, im.k169);
    gxestado_marcador(es, im.marcador);
    vo_imagen_en_uso((int)g->ss); /* el EFECTIVO (R7) */
    return 1;
}
#endif
