/* RKO (23/10/26 16:41) — T7.5: la interfaz de los backends de imagen (docs/f7/imagen.md §3.3). El juego (gx.c y los shims de la FIFO,
 * T7.7-T7.9) produce los bytes de GX de cada frame; un backend los recibe con la vista de la RAM de consola. Hoy: el nulo
 * (backend_null.c: análisis con gxdec, hash y volcado) y el de aurora (gxtrad + backend_aurora.cpp). Nada de un backend
 * escribe en la RAM de consola ni en el tiempo virtual (imagen.md §3.6). */
#ifndef SCON4_GFX_BACKEND_H
#define SCON4_GFX_BACKEND_H

#include "gxdec.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef struct GxBackendConfig {
    const char* ruta_usuario; /* userPath/cachePath de aurora (nunca ~/.local/share/<app> por defecto) */
    const char* volcado;      /* backend nulo: fichero de volcado en texto canónico (NULL = sin volcado) */
} GxBackendConfig;

typedef struct GxBackend {
    const char* nombre;
    int (*iniciar)(const GxBackendConfig* cfg);
    /* la FIFO de un frame (bytes de hardware) y la RAM; devuelve GXDEC_OK o el error de gxdec */
    int (*enviar)(const uint8_t* fifo, uint32_t len, const GxMemView* mem);
    void (*presentar)(void);                          /* la copia de pantalla (BP 0x52 con el bit 14) */
    void (*restaurar)(const GxRegFile* r);            /* tras un rollback: reemitir el registro entero */
    uint64_t (*hash_frame)(void);                     /* hash de gxdec del último frame enviado */
    void (*cerrar)(void);
} GxBackend;

extern const GxBackend gx_backend_nulo;               /* backend_null.c */
/* RKO (23/10/26 17:25) — T7.5: añadido (no cambia lo de arriba) */
extern const GxBackend gx_backend_aurora;             /* backend_aurora.cpp (gxtrad + aurora); solo con SCON4_VENTANA */

#ifdef __cplusplus
}
#endif
#endif
