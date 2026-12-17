/* RKO (23/10/26 17:26) — T7.5: gx_backend_aurora (port/src/gfx/backend_aurora.cpp) enlaza con aurora entera y tiene todas sus
 * funciones. No se llaman: enviar necesita la ventana de aurora abierta (aurora_begin_frame); se engancha en T7.14. */
#include <stdio.h>
#include <string.h>

#include "gfx_backend.h"

int main(void) {
    const GxBackend* b = &gx_backend_aurora;
    if (strcmp(b->nombre, "aurora") != 0 || !b->iniciar || !b->enviar || !b->presentar || !b->restaurar || !b->hash_frame ||
        !b->cerrar) {
        fprintf(stderr, "backend_aurora_enlace: gx_backend_aurora incompleto\n");
        return 1;
    }
    printf("backend_aurora_enlace: OK (%s)\n", b->nombre);
    return 0;
}
