/* RKO (23/10/26 16:56) — T7.5: gxdec_volcar CASO.fifo [CASO.ram] — imprime el texto canónico de gxdec (gxdec.h) del frame
 * CASO.fifo con el registro a cero, para compararlo con el oráculo en Python (tools/gxfifo.py comparar; ctest gxdec_oraculo).
 * CASO.ram: trozos seguidos de [u32 BE dirección física][u32 BE longitud][bytes]; la vista es de 0x01800000 bytes (MEM1) a cero
 * con esos trozos copiados. Sale con 0 si el volcado se escribió (aunque el frame acabe en ERROR) y con 2 si falla la entrada. */
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>

#include "gxdec.h"

#define MEM1 0x01800000u

static uint8_t* leer(const char* ruta, uint32_t* n) {
    FILE* f = fopen(ruta, "rb");
    uint8_t* b = NULL;
    size_t cap = 0, len = 0, k;
    if (f == NULL) return NULL;
    for (;;) {
        if (len == cap) {
            uint8_t* nb;
            cap = cap ? cap * 2 : 65536;
            nb = (uint8_t*)realloc(b, cap);
            if (nb == NULL) {
                free(b);
                fclose(f);
                return NULL;
            }
            b = nb;
        }
        k = fread(b + len, 1, cap - len, f);
        len += k;
        if (k == 0) break;
    }
    fclose(f);
    if (len > 0xFFFFFFFFu) {
        free(b);
        return NULL;
    }
    *n = (uint32_t)len;
    return b;
}

static uint32_t be32(const uint8_t* p) {
    return ((uint32_t)p[0] << 24) | ((uint32_t)p[1] << 16) | ((uint32_t)p[2] << 8) | (uint32_t)p[3];
}

int main(int argc, char** argv) {
    uint8_t *fifo, *ram, *mem;
    uint32_t nfifo = 0, nram = 0, p = 0;
    GxMemView vista;
    if (argc < 2 || argc > 3) {
        fprintf(stderr, "uso: gxdec_volcar CASO.fifo [CASO.ram]\n");
        return 2;
    }
    fifo = leer(argv[1], &nfifo);
    if (fifo == NULL) {
        fprintf(stderr, "gxdec_volcar: no se puede leer %s\n", argv[1]);
        return 2;
    }
    mem = (uint8_t*)calloc(1, MEM1);
    if (mem == NULL) return 2;
    if (argc == 3) {
        ram = leer(argv[2], &nram);
        if (ram == NULL) {
            fprintf(stderr, "gxdec_volcar: no se puede leer %s\n", argv[2]);
            return 2;
        }
        while (p < nram) {
            uint32_t dir, len;
            if (nram - p < 8) {
                fprintf(stderr, "gxdec_volcar: %s: cabecera de trozo cortada en %u\n", argv[2], (unsigned)p);
                return 2;
            }
            dir = be32(ram + p) & 0x3FFFFFFFu;
            len = be32(ram + p + 4);
            p += 8;
            if (len > nram - p || dir > MEM1 || len > MEM1 - dir) {
                fprintf(stderr, "gxdec_volcar: %s: trozo %08x+%u fuera de MEM1 o del fichero\n", argv[2], (unsigned)dir,
                        (unsigned)len);
                return 2;
            }
            {
                uint32_t i;
                for (i = 0; i < len; i++) mem[dir + i] = ram[p + i];
            }
            p += len;
        }
        free(ram);
    }
    vista.base = mem;
    vista.size = MEM1;
    gxdec_volcar(&vista, NULL, fifo, nfifo, stdout);
    free(fifo);
    free(mem);
    return fflush(stdout) == 0 ? 0 : 2;
}
