/* RKO (26/09/26 10:35) — T4.2: carga del main.dol del usuario en la RAM de consola. */
#ifndef PORT_DOLLOAD_H
#define PORT_DOLLOAD_H
#include <stddef.h>
#include <stdint.h>

typedef enum { DOL_UNKNOWN = 0, DOL_G4NJDA, DOL_SG4JDA } DolVariant;

typedef struct DolSection {
    uint32_t file_off, addr, size;
} DolSection;

typedef struct DolInfo {
    DolSection text[7], data[11];
    uint32_t bss_addr, bss_size, entry;
    DolVariant variant;
    char sha1[41];
} DolInfo;

/* Pone a cero el bss y DESPUÉS copia las secciones (en GC el rango bss contiene .sdata/.sdata2).
 * Fija gmem_scon4 según el sha1. Devuelve 0 si va bien; un DOL desconocido se carga igualmente (variant=UNKNOWN)
 * salvo que strict != 0. */
int dol_load(const char* path, DolInfo* out, int strict);
int dol_load_buf(const uint8_t* data, size_t size, DolInfo* out, int strict);
const char* dol_variant_name(DolVariant v);
#endif
