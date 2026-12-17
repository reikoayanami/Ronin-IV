/* RKO (26/09/26 10:50) — T4.2: carga del main.dol del usuario en la RAM de consola (plan F4.2).
 * Orden: bss a cero y DESPUÉS las secciones (el rango bss de un DOL de GC abarca .sdata/.sbss/.sdata2…).
 * La variante se decide por sha1 (docs/orig.md) y fija gmem_scon4 → SCON4() en el código de juego. */
#include "dolload.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "guestmem.h"
#include "sha1.h"

static const struct {
    const char* sha1;
    DolVariant v;
} KNOWN[] = {
    {"0eb4cc3bd4c7363f8cb7baff79de7a964cbdeadb", DOL_G4NJDA},
    {"40bb952936c31191162d5a9d1c761d68f2f9ba05", DOL_SG4JDA},
};

const char* dol_variant_name(DolVariant v) {
    return v == DOL_G4NJDA ? "G4NJDA" : v == DOL_SG4JDA ? "SG4JDA" : "desconocido";
}

static uint32_t be32(const uint8_t* p) { return (uint32_t)p[0] << 24 | p[1] << 16 | p[2] << 8 | p[3]; }

static int in_mem1(uint32_t addr, uint32_t size) {
    return addr >= 0x80000000u && size <= GMEM_MEM1_SIZE && addr - 0x80000000u <= GMEM_MEM1_SIZE - size;
}

int dol_load(const char* path, DolInfo* out, int strict) {
    FILE* f = fopen(path, "rb");
    if (!f) {
        perror(path);
        return -1;
    }
    fseek(f, 0, SEEK_END);
    long len = ftell(f);
    fseek(f, 0, SEEK_SET);
    uint8_t* d = len > 0x100 ? malloc((size_t)len) : NULL;
    if (!d || fread(d, 1, (size_t)len, f) != (size_t)len) {
        fprintf(stderr, "dol: no se puede leer %s\n", path);
        fclose(f);
        free(d);
        return -1;
    }
    fclose(f);
    int r = dol_load_buf(d, (size_t)len, out, strict);
    free(d);
    return r;
}

/* RKO (26/09/26 12:30) — T4.4: carga desde memoria (el DOL puede venir de la ISO, ver boot.c). */
int dol_load_buf(const uint8_t* d, size_t size, DolInfo* out, int strict) {
    long len = (long)size;
    memset(out, 0, sizeof(*out));
    sha1_hex(d, (size_t)len, out->sha1);
    for (size_t i = 0; i < sizeof(KNOWN) / sizeof(KNOWN[0]); i++)
        if (!strcmp(out->sha1, KNOWN[i].sha1)) out->variant = KNOWN[i].v;
    if (out->variant == DOL_UNKNOWN && strict) {
        fprintf(stderr, "dol: sha1 %s no es G4NJDA ni SG4JDA (ver docs/orig.md)\n", out->sha1);
        return -1;
    }
    for (int i = 0; i < 18; i++) {
        DolSection* s = i < 7 ? &out->text[i] : &out->data[i - 7];
        s->file_off = be32(d + 4 * i);
        s->addr = be32(d + 0x48 + 4 * i);
        s->size = be32(d + 0x90 + 4 * i);
    }
    out->bss_addr = be32(d + 0xD8);
    out->bss_size = be32(d + 0xDC);
    out->entry = be32(d + 0xE0);

    if (out->bss_size) {
        if (!in_mem1(out->bss_addr, out->bss_size)) goto bad;
        memset(gmem_host(out->bss_addr), 0, out->bss_size);
    }
    for (int i = 0; i < 18; i++) {
        DolSection* s = i < 7 ? &out->text[i] : &out->data[i - 7];
        if (!s->size) continue;
        if (!in_mem1(s->addr, s->size) || s->file_off > (uint32_t)len || s->size > (uint32_t)len - s->file_off)
            goto bad;
        memcpy(gmem_host(s->addr), d + s->file_off, s->size);
    }
    gmem_scon4 = out->variant == DOL_SG4JDA;
    return 0;
bad:
    fprintf(stderr, "dol: sección fuera de MEM1 o del fichero\n");
    return -1;
}
