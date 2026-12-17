/* RKO (10/12/26 13:59) — T9.17 (A): las pantallas de la app de la Vita (encontrada / no encontrada / versión equivocada / dañada) con ImGui sobre vitaGL
 * (imgui_impl_vgl.h, el backend de T9.16a). Solo la Vita. Los textos son los de iso_buscar.c (es/en). */
#ifndef SCON4_VITA_APP_PANTALLA_H
#define SCON4_VITA_APP_PANTALLA_H
#include "iso_buscar.h"
#ifdef __cplusplus
extern "C" {
#endif

typedef struct AppVista {
    int idioma;               /* ISO_ES / ISO_EN */
    const IsoBusqueda* b;
    double libre_mib, cdram_mib, phycont_mib; /* sceKernelGetFreeMemorySize al arrancar */
    unsigned monton_mib;      /* el montón de newlib reservado */
    const char* aviso;        /* carpetas que no se pudieron crear… (vacío = nada) */
    const char* version;      /* la de la app */
    const IsoSondeo* sondeo;  /* RKO (10/12/26 14:09) — T9.17 (A), e2: uma0/imc0 (informativo, una línea discreta) */
    int n_sondeo;
} AppVista;

/* ImGui, la fuente y el programa del backend (gxp_dir NULL: se compila al arrancar). 0 = bien; si no, el texto en err */
int app_pantalla_iniciar(const char* vgl_md5, char* err, unsigned n);
/* un frame (sin el swap) */
void app_pantalla_frame(const AppVista* v);

#ifdef __cplusplus
}
#endif
#endif
