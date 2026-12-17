/* RKO (15/11/26 14:23) — T8.4 (B): el interruptor SCON4_TARJETA y las imágenes de la tarjeta (contrato en os/tarjeta.h). El formato, escrito
 * desde el SDK (zeldaret/tp libs/dolphin/src/card/CARDFormat.c y CARDCheck.c, CC0): es el gemelo en C de tools/tarjeta.py (la prueba compara
 * la imagen ref y la de una carpeta GCI byte a byte con la de Python). La imagen vive en memoria del host (malloc, solo si el modo no es NO);
 * lo que escriba el SDK se queda en ella (la escritura persistente y atómica de los .gci y del .raw es de T8.7).
 * RKO (17/11/26 14:58) — T8.7 (A): y ahora llega al disco (gci: y raw:, al final de cada operación del CARD; contrato en os/tarjeta.h, bloque
 * «T8.7»), con la regla de encendido al jugar, la clave de la imagen para las grabaciones y las funciones del formato para la herramienta. */
#include <dirent.h>
#include <errno.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <strings.h>
#include <time.h> /* T9.19 (C): clock_gettime/nanosleep del volcado diferido */

#include "os/tarjeta.h"

#define SISTEMA 5
#define MAX_FICHEROS 127

const u8 TARJETA_REF_FLASHID[12] = {'S', 'C', 'O', 'N', '4', ' ', 'R', 'E', 'F', ' ', '0', '1'};

static int modo;            /* TARJETA_*; fijo desde el arranque */
static int ranura_que[2];   /* lo que hay en cada ranura */
static u8* ranura_img[2];   /* imagen de la tarjeta (memoria de la consola fuera de MEM1, como la ARAM) */
static u32 ranura_len[2];
static char descripcion[1200];

/* ---------------------------------------------------------------------------------------------------- formato ---- */
static void be16(u8* p, u16 v) { p[0] = (u8)(v >> 8), p[1] = (u8)v; }
static void be32(u8* p, u32 v) { be16(p, (u16)(v >> 16)), be16(p + 2, (u16)v); }
static u16 rd16(const u8* p) { return (u16)((p[0] << 8) | p[1]); }
static u32 rd32(const u8* p) { return ((u32)rd16(p) << 16) | rd16(p + 2); }

/* __CARDCheckSum */
static void suma16(const u8* p, u32 len, u16* s, u16* si) {
    u16 a = 0, b = 0;
    u32 i;
    for (i = 0; i + 1 < len; i += 2) {
        u16 w = rd16(p + i);
        a = (u16)(a + w);
        b = (u16)(b + (u16)~w);
    }
    *s = a == 0xFFFF ? 0 : a;
    *si = b == 0xFFFF ? 0 : b;
}

/* los desplazamientos de la serie (el bucle de __CARDFormatRegionAsync y VerifyID: OSTime con signo de 64 bits) */
static void lcg(s64 semilla, u8 out[12]) {
    s64 r = semilla;
    int i;
    for (i = 0; i < 12; i++) {
        r = (s64)((u64)r * 1103515245u + 12345u) >> 16;
        out[i] = (u8)r;
        r = ((s64)((u64)r * 1103515245u + 12345u) >> 16) & 0x7FFF;
    }
}

void tarjeta_flashid_de(const u8* cab, u8 flashid[12]) {
    u8 d[12];
    s64 hora = (s64)(((u64)rd32(cab + 12) << 32) | rd32(cab + 16));
    int i;
    lcg(hora, d);
    for (i = 0; i < 12; i++) flashid[i] = (u8)(cab[i] - d[i]);
}

u32 tarjeta_id_de(u32 len) {
    u32 mb = len / (1024u * 1024u / 8u);
    if (len % (1024u * 1024u / 8u)) return 0;
    switch (mb) {
    case 4: case 8: case 16: case 32: case 64: case 128: return mb;
    default: return 0;
    }
}

static void poner_suma_dir(u8* b, u16 codigo) {
    u16 s, si;
    be16(b + 0x1FFA, codigo);
    suma16(b, 0x1FFC, &s, &si);
    be16(b + 0x1FFC, s), be16(b + 0x1FFE, si);
}

static void poner_suma_fat(u8* b) {
    u16 s, si;
    suma16(b + 4, TARJETA_BLOQUE - 4, &s, &si);
    be16(b, s), be16(b + 2, si);
}

u8* tarjeta_formatear(u32 utiles, u16 encode, const u8 flashid[12], s64 hora, u32* len) {
    u32 mb, total, i;
    u8 d[12];
    u16 s, si;
    u8* img;

    switch (utiles) {
    case 59: mb = 4; break;
    case 251: mb = 16; break;
    case 1019: mb = 64; break;
    case 2043: mb = 128; break;
    default: return NULL;
    }
    total = mb * 1024u * 1024u / 8u / TARJETA_BLOQUE;
    img = malloc((size_t)total * TARJETA_BLOQUE);
    if (img == NULL) return NULL;
    memset(img, 0xFF, (size_t)total * TARJETA_BLOQUE);
    /* bloque 0: el CARDID */
    lcg(hora, d);
    for (i = 0; i < 12; i++) img[i] = (u8)(flashid[i] + d[i]);
    be32(img + 12, (u32)((u64)hora >> 32)), be32(img + 16, (u32)hora);
    be32(img + 20, 0);           /* SRAM counterBias (la del port, a cero) */
    be32(img + 24, 0);           /* SRAM language */
    be32(img + 28, gos_vi_dtv()); /* dvdstatus = __VIRegs[55] */
    be16(img + 0x20, 0), be16(img + 0x22, (u16)mb), be16(img + 0x24, encode);
    suma16(img, 0x1FC, &s, &si);
    be16(img + 0x1FC, s), be16(img + 0x1FE, si);
    for (i = 0; i < 2; i++) {
        u8* dir = img + (1 + i) * TARJETA_BLOQUE;
        u8* fat = img + (3 + i) * TARJETA_BLOQUE;
        poner_suma_dir(dir, (u16)i);
        memset(fat, 0, TARJETA_BLOQUE);
        be16(fat + 4, (u16)i), be16(fat + 6, (u16)(total - SISTEMA)), be16(fat + 8, SISTEMA - 1);
        poner_suma_fat(fat);
    }
    *len = total * TARJETA_BLOQUE;
    return img;
}

static int cmp_nombres(const void* a, const void* b) { return strcmp(*(char* const*)a, *(char* const*)b); }

/* RKO (17/11/26 14:39) — T8.7 (A): con el tamaño de la tarjeta (TARJETA_BLOQUES_GCI: 251 en la Vita) y, si se pide, los nombres de los .gci
 * en el orden en que quedan en el directorio (el k-ésimo fichero del directorio sale del k-ésimo nombre): la persistencia sabe así a qué
 * fichero del host volcar cada partida */
/* RKO (17/11/26 15:18) — T8.7 (R): `omitir` (la carpeta por defecto de la regla de encendido, gos_tarjeta_arranque): un .gci que no se puede cargar
 * (corto, de longitud que no casa, repetido, que no cabe) no tumba el arranque: un aviso en stderr y se salta, como hace Dolphin con su
 * carpeta GCI; el fichero se queda en el disco sin tocar (no entra en `nombres`: la persistencia no lo conoce). Sin `omitir` (gci: de
 * SCON4_TARJETA, la herramienta, las pruebas), lo de siempre: el primero que falla para todo. */
static u8* construir(const char* carpeta, u32 utiles, u32* len, char* err, size_t nerr, char*** nombres_out, size_t* n_out, int omitir) {
    DIR* dh = opendir(carpeta);
    struct dirent* de;
    char** nombres = NULL;
    size_t n = 0, cap = 0, k, ns = 0; /* T8.7 (R): ns = ficheros ya puestos (su entrada del directorio y su nombre en nombres[ns]) */
    u8 *img = NULL, dirb[TARJETA_BLOQUE], fat[TARJETA_BLOQUE];
    u32 total, libres, ultimo, i;

    if (dh == NULL) {
        snprintf(err, nerr, "no se puede abrir la carpeta «%s»: %s", carpeta, strerror(errno));
        return NULL;
    }
    while ((de = readdir(dh)) != NULL) {
        size_t l = strlen(de->d_name);
        if (l < 4 || strcasecmp(de->d_name + l - 4, ".gci") != 0) continue;
        if (n == cap) nombres = realloc(nombres, (cap = cap ? cap * 2 : 16) * sizeof(char*));
        nombres[n++] = strdup(de->d_name);
    }
    closedir(dh);
    if (n > 0) qsort(nombres, n, sizeof(char*), cmp_nombres); /* RKO (17/11/26 15:06) — T8.7 (orq): con la carpeta vacía nombres es NULL y UBSan (check.sh) marcaba el qsort */

    img = tarjeta_formatear(utiles, 1, TARJETA_REF_FLASHID, TARJETA_REF_HORA, len);
    if (img == NULL) {
        snprintf(err, nerr, "%u bloques no es un tamaño de tarjeta (o sin memoria)", utiles);
        for (k = 0; k < n; k++) free(nombres[k]);
        free(nombres);
        return NULL;
    }
    total = *len / TARJETA_BLOQUE;
    memcpy(dirb, img + TARJETA_BLOQUE, TARJETA_BLOQUE);
    memcpy(fat, img + 3 * TARJETA_BLOQUE, TARJETA_BLOQUE);
    libres = rd16(fat + 6), ultimo = rd16(fat + 8);
    for (k = 0; k < n && img; k++) {
        char ruta[4096];
        FILE* f;
        long tam;
        u8 ent[0x40];
        u32 nb, b, j, puestos = 0;

        snprintf(ruta, sizeof ruta, "%s/%s", carpeta, nombres[k]);
        f = fopen(ruta, "rb");
        if (f == NULL || fseek(f, 0, SEEK_END) != 0 || (tam = ftell(f)) < 0 || fseek(f, 0, SEEK_SET) != 0 ||
            tam < 0x40 + (long)TARJETA_BLOQUE || fread(ent, 1, 0x40, f) != 0x40) {
            snprintf(err, nerr, "%s: no se puede leer o es demasiado corto", ruta);
            goto mal;
        }
        nb = rd16(ent + 0x38);
        if (nb == 0 || (long)(0x40 + nb * TARJETA_BLOQUE) != tam) {
            snprintf(err, nerr, "%s: %ld B no casan con la longitud de la entrada (%u bloques)", ruta, tam, nb);
            goto mal;
        }
        for (j = 0; j < ns; j++) { /* repetido: mismo juego, compañía y nombre */
            const u8* o = dirb + j * 0x40;
            if (memcmp(o, ent, 6) == 0 && strncmp((const char*)o + 8, (const char*)ent + 8, 32) == 0) {
                snprintf(err, nerr, "%s: fichero repetido en la tarjeta", ruta);
                goto mal;
            }
        }
        if (ns >= MAX_FICHEROS) {
            snprintf(err, nerr, "%s: no cabe (más de %d ficheros)", ruta, MAX_FICHEROS);
            goto mal;
        }
        if (nb > libres) {
            snprintf(err, nerr, "%s: no cabe (%u bloques; quedan %u)", ruta, nb, libres);
            goto mal;
        }
        for (j = 0; j < nb; j++) {
            b = ultimo + 1 + j;
            be16(fat + b * 2, (u16)(j + 1 < nb ? b + 1 : 0xFFFF));
            puestos = j + 1;
            if (fread(img + b * TARJETA_BLOQUE, 1, TARJETA_BLOQUE, f) != TARJETA_BLOQUE) {
                snprintf(err, nerr, "%s: lectura corta", ruta);
                goto mal;
            }
        }
        be16(ent + 0x36, (u16)(ultimo + 1));
        ultimo += nb;
        libres -= nb;
        memcpy(dirb + ns * 0x40, ent, 0x40);
        nombres[ns++] = nombres[k]; /* k ≥ ns: el k-ésimo nombre pasa a ser el del ns-ésimo fichero */
        fclose(f);
        continue;
    mal:
        if (f) fclose(f);
        if (omitir) { /* T8.7 (R): se deshace lo que hubiera puesto (la FAT a 0 y los bloques a 0xFF, como formateados) y se salta */
            for (j = 0; j < puestos; j++) {
                be16(fat + (ultimo + 1 + j) * 2, 0);
                memset(img + (ultimo + 1 + j) * TARJETA_BLOQUE, 0xFF, TARJETA_BLOQUE);
            }
            fprintf(stderr, "scon4: tarjeta: %s: se salta (el fichero se queda como está)\n", err);
            free(nombres[k]);
            nombres[k] = NULL;
            err[0] = '\0';
            continue;
        }
        free(img);
        img = NULL;
    }
    if (img) { /* T8.7 (R): los que se saltaron ya están liberados; quedan los ns puestos, en orden */
        for (k = ns; k < n; k++) nombres[k] = NULL;
        n = ns;
    }
    if (img) {
        be16(fat + 6, (u16)libres), be16(fat + 8, (u16)ultimo);
        for (i = 0; i < 2; i++) {
            u8* d = img + (1 + i) * TARJETA_BLOQUE;
            u8* f2 = img + (3 + i) * TARJETA_BLOQUE;
            memcpy(d, dirb, TARJETA_BLOQUE);
            poner_suma_dir(d, (u16)i);
            memcpy(f2, fat, TARJETA_BLOQUE);
            be16(f2 + 4, (u16)i);
            poner_suma_fat(f2);
        }
        (void)total;
    }
    if (img && nombres_out) {
        *nombres_out = nombres, *n_out = n;
        return img;
    }
    for (k = 0; k < n; k++) free(nombres[k]);
    free(nombres);
    return img;
}

u8* tarjeta_construir_gci(const char* carpeta, u32* len, char* err, size_t nerr) {
    return construir(carpeta, 2043, len, err, nerr, NULL, NULL, 0);
}

u8* tarjeta_construir_gci_n(const char* carpeta, u32 utiles, u32* len, char* err, size_t nerr) {
    return construir(carpeta, utiles, len, err, nerr, NULL, NULL, 0);
}

u8* tarjeta_leer_raw(const char* ruta, u32* len, char* err, size_t nerr) {
    FILE* f = fopen(ruta, "rb");
    long tam;
    u8* img;

    if (f == NULL || fseek(f, 0, SEEK_END) != 0 || (tam = ftell(f)) < 0 || fseek(f, 0, SEEK_SET) != 0) {
        snprintf(err, nerr, "no se puede leer «%s»: %s", ruta, strerror(errno));
        if (f) fclose(f);
        return NULL;
    }
    if (tam > 0x01000000L || tarjeta_id_de((u32)tam) == 0) {
        snprintf(err, nerr, "«%s»: %ld B no es el tamaño de una tarjeta (512 KiB, 1, 2, 4, 8 o 16 MiB)", ruta, tam);
        fclose(f);
        return NULL;
    }
    img = malloc((size_t)tam);
    if (img == NULL || fread(img, 1, (size_t)tam, f) != (size_t)tam) {
        snprintf(err, nerr, "«%s»: lectura corta", ruta);
        free(img);
        fclose(f);
        return NULL;
    }
    fclose(f);
    *len = (u32)tam;
    return img;
}

/* ------------------------------------------------------------------------------------------------ interruptor ---- */
int tarjeta_ranura(s32 chan, u8** img, u32* len) {
    if (chan < 0 || chan > 1) return TARJETA_VACIA;
    if (img) *img = ranura_img[chan];
    if (len) *len = ranura_len[chan];
    return ranura_que[chan];
}

int tarjeta_ranura_poner(s32 chan, int que, const u8* img, u32 len) {
    u8* copia = NULL;

    if (chan < 0 || chan > 1) return -1;
    if (que == TARJETA_MEMORIA) {
        if (img == NULL || tarjeta_id_de(len) == 0 || (copia = malloc(len)) == NULL) return -1;
        memcpy(copia, img, len);
    } else if (que != TARJETA_VACIA && que != TARJETA_OTRO) {
        return -1;
    }
    free(ranura_img[chan]);
    ranura_img[chan] = copia;
    ranura_len[chan] = copia ? len : 0;
    ranura_que[chan] = que;
    return 0;
}

u8* gos_tarjeta_imagen(s32 chan, u32* len) {
    if (chan < 0 || chan > 1 || ranura_que[chan] != TARJETA_MEMORIA) {
        if (len) *len = 0;
        return NULL;
    }
    if (len) *len = ranura_len[chan];
    return ranura_img[chan];
}

int gos_tarjeta(void) { return modo; }

const char* gos_tarjeta_descripcion(void) { return modo == TARJETA_NO ? NULL : descripcion; }

/* ------------------------------------------------------------------------- T8.7 (A): el almacenamiento en el host ---- */
/* Lo que se volcó por última vez de cada fichero de la carpeta GCI: su identidad (juego y compañía, +0x00-0x05, y nombre, +0x08-0x27, como
 * HasSameIdentity de Dolphin), el fichero del host y el FNV de su .gci tal como estaba en la imagen. Un fichero de la imagen cuyo .gci ya no
 * da ese FNV se vuelca; uno que ya no está en el directorio pasa a «.deleted». Estado de herramienta (estado_host.tsv): el juego no lo ve. */
typedef struct Volcado {
    u8 id[38];
    char* nombre; /* ruta del host (malloc) */
    u64 fnv;
} Volcado;

static Volcado volc[TARJETA_MAX_FICHEROS + 1];
static int nvolc;
static char* destino;     /* gci: la carpeta; raw: la ruta (malloc) */
static int persiste;      /* 1: gci:/raw: con permiso de escritura (gos_tarjeta_persiste) */
static int sucia;         /* la imagen de la ranura A ha cambiado desde el último volcado completo */
/* RKO (17/11/26 15:17) — T8.7 (R): hay una operación del CARD a medias (un borrado o un programa desde el último __CARDPutControlBlock). Al salir
 * (atexit: exit(4), exit(5), la ventana que se cierra) NO se vuelca una imagen a medias: el SDK escribe los bloques de la partida en su sitio
 * y el .gci saldría con unos bloques nuevos y otros viejos (la suma propia mal: «partida dañada»), encima del bueno de la operación anterior
 * (build/t87/r/corte: tarjeta_g4_guardar_cargar cortado con el tope en los retrace 3544-3550). Herramienta (estado_host.tsv). */
static int en_curso;
static int fallar_etapa, fallar_n; /* pruebas: fallos de E/S simulados */
static char clave[40] = "no";

u64 tarjeta_fnv(const u8* p, u32 len) {
    u64 h = UINT64_C(0xCBF29CE484222325);
    u32 i;
    for (i = 0; i < len; i++) h = (h ^ p[i]) * UINT64_C(0x100000001B3);
    return h;
}

/* las copias vigentes del directorio y de la FAT (VerifyDir/VerifyFAT: la de checkCode mayor de las que tienen bien la suma; con empate, la 0,
 * como max() de tools/tarjeta.py). -1 con el motivo. */
static int vigentes(const u8* img, u32 len, int* cd, int* cf, char* err, size_t nerr) {
    int ok_d[2], ok_f[2], i;
    u16 s, si;

    if (len % TARJETA_BLOQUE || len / TARJETA_BLOQUE < 8 || len / TARJETA_BLOQUE > 0x10000) {
        snprintf(err, nerr, "%u B no es una imagen de tarjeta", len);
        return -1;
    }
    for (i = 0; i < 2; i++) {
        const u8* d = img + (1 + i) * TARJETA_BLOQUE;
        const u8* f = img + (3 + i) * TARJETA_BLOQUE;
        suma16(d, 0x1FFC, &s, &si);
        ok_d[i] = rd16(d + 0x1FFC) == s && rd16(d + 0x1FFE) == si;
        suma16(f + 4, TARJETA_BLOQUE - 4, &s, &si);
        ok_f[i] = rd16(f) == s && rd16(f + 2) == si;
    }
    if (!(ok_d[0] || ok_d[1]) || !(ok_f[0] || ok_f[1])) {
        snprintf(err, nerr, "sin directorio o FAT válidos (BROKEN)");
        return -1;
    }
    *cd = !ok_d[0] ? 1 : !ok_d[1] ? 0 : (s16)rd16(img + 2 * TARJETA_BLOQUE + 0x1FFA) > (s16)rd16(img + TARJETA_BLOQUE + 0x1FFA);
    *cf = !ok_f[0] ? 1 : !ok_f[1] ? 0 : (s16)rd16(img + 4 * TARJETA_BLOQUE + 4) > (s16)rd16(img + 3 * TARJETA_BLOQUE + 4);
    return 0;
}

int tarjeta_listar(const u8* img, u32 len, TarjetaFichero* out, char* err, size_t nerr) {
    int cd, cf, n = 0, k;
    const u8* d;

    if (vigentes(img, len, &cd, &cf, err, nerr) != 0) return -1;
    d = img + (1 + cd) * TARJETA_BLOQUE;
    for (k = 0; k < TARJETA_MAX_FICHEROS; k++) {
        const u8* e = d + k * TARJETA_DENTRY;
        if (e[0] == 0xFF) continue; /* entrada libre (CARDDelete la pone entera a 0xFF; el SDK mira gameName[0]) */
        memcpy(out[n].dentry, e, TARJETA_DENTRY);
        out[n].slot = (u16)k;
        out[n].primero = rd16(e + 0x36);
        out[n].bloques = rd16(e + 0x38);
        n++;
    }
    return n;
}

u8* tarjeta_gci_de(const u8* img, u32 len, const TarjetaFichero* f, u32* gci_len) {
    int cd, cf;
    char err[80];
    const u8* fat;
    u32 total = len / TARJETA_BLOQUE, j, b;
    u8* g;

    if (vigentes(img, len, &cd, &cf, err, sizeof err) != 0 || f->bloques == 0) return NULL;
    fat = img + (3 + cf) * TARJETA_BLOQUE;
    g = malloc(TARJETA_DENTRY + (size_t)f->bloques * TARJETA_BLOQUE);
    if (g == NULL) return NULL;
    memcpy(g, f->dentry, TARJETA_DENTRY);
    for (j = 0, b = f->primero; j < f->bloques; j++) {
        if (b < SISTEMA || b >= total) {
            free(g);
            return NULL;
        }
        memcpy(g + TARJETA_DENTRY + j * TARJETA_BLOQUE, img + b * TARJETA_BLOQUE, TARJETA_BLOQUE);
        b = rd16(fat + b * 2);
    }
    if (b != 0xFFFF) { /* la cadena no acaba donde dice la entrada */
        free(g);
        return NULL;
    }
    *gci_len = TARJETA_DENTRY + (u32)f->bloques * TARJETA_BLOQUE;
    return g;
}

/* el directorio y la FAT nuevos van a la copia que NO es la vigente, con checkCode + 1 (__CARDUpdateDir / __CARDUpdateFatBlock) */
static void poner_copias(u8* img, int cd, int cf, u8* dirn, u8* fatn) {
    poner_suma_dir(dirn, (u16)(rd16(img + (1 + cd) * TARJETA_BLOQUE + 0x1FFA) + 1));
    memcpy(img + (2 - cd) * TARJETA_BLOQUE, dirn, TARJETA_BLOQUE);
    be16(fatn + 4, (u16)(rd16(img + (3 + cf) * TARJETA_BLOQUE + 4) + 1));
    poner_suma_fat(fatn);
    memcpy(img + (4 - cf) * TARJETA_BLOQUE, fatn, TARJETA_BLOQUE);
}

static int misma_identidad(const u8* a, const u8* b) { return memcmp(a, b, 6) == 0 && memcmp(a + 8, b + 8, 32) == 0; }

int tarjeta_anadir_gci(u8* img, u32 len, const u8* gci, u32 gci_len, char* err, size_t nerr) {
    int cd, cf, k, libre = -1;
    u32 total = len / TARJETA_BLOQUE, nb, j, cur, ini = 0xFFFF, ant = 0xFFFF, cuenta = 0;
    u8 *dirn, *fatn;
    u32* bloques;

    if (gci_len < TARJETA_DENTRY + TARJETA_BLOQUE || (nb = rd16(gci + 0x38)) == 0 ||
        gci_len != TARJETA_DENTRY + nb * TARJETA_BLOQUE) {
        snprintf(err, nerr, "%u B no casan con la longitud de la entrada del .gci", gci_len);
        return -1;
    }
    if (vigentes(img, len, &cd, &cf, err, nerr) != 0) return -1;
    dirn = malloc(2 * TARJETA_BLOQUE);
    bloques = malloc(nb * sizeof(u32));
    if (dirn == NULL || bloques == NULL) {
        free(dirn), free(bloques);
        snprintf(err, nerr, "sin memoria");
        return -1;
    }
    fatn = dirn + TARJETA_BLOQUE;
    memcpy(dirn, img + (1 + cd) * TARJETA_BLOQUE, TARJETA_BLOQUE);
    memcpy(fatn, img + (3 + cf) * TARJETA_BLOQUE, TARJETA_BLOQUE);
    for (k = 0; k < TARJETA_MAX_FICHEROS; k++) {
        const u8* e = dirn + k * TARJETA_DENTRY;
        if (e[0] == 0xFF) {
            if (libre < 0) libre = k;
        } else if (misma_identidad(e, gci)) {
            snprintf(err, nerr, "ya hay un fichero con ese juego, compañía y nombre (EXIST)");
            goto mal;
        }
    }
    if (libre < 0) {
        snprintf(err, nerr, "no quedan entradas en el directorio (NOENT)");
        goto mal;
    }
    if (rd16(fatn + 6) < nb) {
        snprintf(err, nerr, "no cabe: %u bloques y quedan %u (INSSPACE)", nb, rd16(fatn + 6));
        goto mal;
    }
    /* __CARDAllocBlock */
    cur = rd16(fatn + 8);
    for (j = 0; j < nb;) {
        if (++cuenta > total - SISTEMA) {
            snprintf(err, nerr, "la FAT no tiene los bloques libres que dice (BROKEN)");
            goto mal;
        }
        if (++cur < SISTEMA || cur >= total) cur = SISTEMA;
        if (rd16(fatn + cur * 2) == 0) {
            if (ini == 0xFFFF) ini = cur;
            else be16(fatn + ant * 2, (u16)cur);
            ant = cur;
            be16(fatn + cur * 2, 0xFFFF);
            bloques[j++] = cur;
        }
    }
    be16(fatn + 6, (u16)(rd16(fatn + 6) - nb));
    be16(fatn + 8, (u16)cur);
    memcpy(dirn + libre * TARJETA_DENTRY, gci, TARJETA_DENTRY);
    be16(dirn + libre * TARJETA_DENTRY + 0x36, (u16)ini);
    for (j = 0; j < nb; j++) memcpy(img + bloques[j] * TARJETA_BLOQUE, gci + TARJETA_DENTRY + j * TARJETA_BLOQUE, TARJETA_BLOQUE);
    poner_copias(img, cd, cf, dirn, fatn);
    free(dirn), free(bloques);
    return 0;
mal:
    free(dirn), free(bloques);
    return -1;
}

int tarjeta_quitar(u8* img, u32 len, u16 slot, char* err, size_t nerr) {
    int cd, cf;
    u32 total = len / TARJETA_BLOQUE, b, n = 0;
    u8 *dirn, *fatn, *e;

    if (slot >= TARJETA_MAX_FICHEROS || vigentes(img, len, &cd, &cf, err, nerr) != 0) {
        if (slot >= TARJETA_MAX_FICHEROS) snprintf(err, nerr, "entrada %u fuera del directorio", slot);
        return -1;
    }
    if ((dirn = malloc(2 * TARJETA_BLOQUE)) == NULL) {
        snprintf(err, nerr, "sin memoria");
        return -1;
    }
    fatn = dirn + TARJETA_BLOQUE;
    memcpy(dirn, img + (1 + cd) * TARJETA_BLOQUE, TARJETA_BLOQUE);
    memcpy(fatn, img + (3 + cf) * TARJETA_BLOQUE, TARJETA_BLOQUE);
    e = dirn + slot * TARJETA_DENTRY;
    if (e[0] == 0xFF) {
        snprintf(err, nerr, "la entrada %u está libre", slot);
        free(dirn);
        return -1;
    }
    b = rd16(e + 0x36);
    memset(e, 0xFF, TARJETA_DENTRY); /* CARDDelete */
    while (b != 0xFFFF && b >= SISTEMA && b < total && n++ < total) { /* __CARDFreeBlock */
        u32 sig = rd16(fatn + b * 2);
        be16(fatn + b * 2, 0);
        be16(fatn + 6, (u16)(rd16(fatn + 6) + 1));
        b = sig;
    }
    poner_copias(img, cd, cf, dirn, fatn);
    free(dirn);
    return 0;
}

void tarjeta_nombre_gci(const u8* e, char* out, size_t n) {
    char crudo[48];
    size_t l = 0, o = 0, i;
    int parte;

    /* GenerateDefaultGCIFilename: «maker-gamecode-nombre.gci», cada parte hasta su primer nulo */
    for (parte = 0; parte < 3; parte++) {
        const u8* p = parte == 0 ? e + 4 : parte == 1 ? e : e + 8;
        size_t m = parte == 0 ? 2 : parte == 1 ? 4 : 32;
        for (i = 0; i < m && p[i]; i++) crudo[l++] = (char)p[i];
        if (parte < 2) crudo[l++] = '-';
    }
    memcpy(crudo + l, ".gci", 4), l += 4;
    /* Common::EscapeFileName */
    for (i = 0; i < l && o + 13 < n; i++) {
        u8 c = (u8)crudo[i];
        if (c == '_' && i + 1 < l && crudo[i + 1] == '_') {
            memcpy(out + o, "__5f____5f__", 12), o += 12, i++;
        } else if (c <= 0x1F || c >= 0x7F || strchr("\"*/:<>?\\|", c)) {
            o += (size_t)snprintf(out + o, n - o, "__%02x__", c);
        } else {
            out[o++] = (char)c;
        }
    }
    if (n) out[o < n ? o : n - 1] = '\0';
}

/* ---- escritura atómica ---- */
#if defined(_WIN32)
#include <io.h>
#include <windows.h>
#include <fcntl.h>  /* RKO (11/12/26 18:44) — T10.1 (F10): la secuencia de la Vita en el PC (TARJETA_SECUENCIA_BAK) usa open/fsync también en Windows */
#include <unistd.h>
#elif !defined(__vita__)
#include <fcntl.h>
#include <sys/stat.h>
#include <unistd.h>
#else
#include <sys/stat.h>
#endif

void gos_tarjeta_fallar_es(int etapa, int n) { fallar_etapa = etapa, fallar_n = n; }

/* RKO (08/12/26 11:31) — T9.15 (B): los cortes de prueba (Hecho 4c): con gos_tarjeta_corte_es(N) o SCON4_TARJETA_CORTE=N, la N-ésima llamada a
 * falla() (antes de la N-ésima operación de E/S del volcado o de la recuperación del .bak) termina el proceso en el acto con 80 + etapa, como
 * cerrar la app desde fuera: ni atexit ni nada a medias que se cierre. Sin armar (0, lo de producción) cuesta un if. */
static long corte_n, corte_cuenta;
void gos_tarjeta_corte_es(long n) { corte_n = n, corte_cuenta = 0; }

static int falla(int etapa) {
    if (corte_n > 0 && ++corte_cuenta == corte_n) { /* T9.15 (B) */
        fprintf(stderr, "scon4: tarjeta: CORTE de prueba en la operación de E/S %ld (etapa %d)\n", corte_n, etapa);
        fflush(stderr);
        _Exit(80 + etapa);
    }
    if (fallar_n > 0 && fallar_etapa == etapa) {
        fallar_n--;
        errno = EIO;
        return 1;
    }
    return 0;
}

static int renombrar(const char* de, const char* a) { /* sobrescribiendo (en la Vita, borrando antes) */
    if (falla(3)) return -1;
#if defined(_WIN32)
    if (!MoveFileExA(de, a, MOVEFILE_REPLACE_EXISTING | MOVEFILE_WRITE_THROUGH)) {
        errno = EIO;
        return -1;
    }
    return 0;
#else
#if defined(__vita__)
    remove(a);
#endif
    return rename(de, a);
#endif
}

/* RKO (08/12/26 11:28) — T9.15 (A): la secuencia .bak de la Vita (fila 44; ADR 008 §Tarjeta), sobre seis primitivas de E/S: en la Vita, sceIo* con
 * sceIoSyncByFd antes de cerrar (newlib no la hace: fflush no llega al almacenamiento); con -DTARJETA_SECUENCIA_BAK en el PC (solo pruebas: el
 * ejecutable de cortes de B), POSIX con un rename que NO sobrescribe, como sceIoRename. falla(k) delante de CADA paso (los cortes simulados de
 * B; etapas: 1 abrir el .tmp, 2 cada trozo escrito, 4 sync, 5 cerrar, 6 borrar un .bak viejo, 7 RUTA → .bak, 3 .tmp → RUTA, 8 borrar el .bak,
 * 9 .bak → RUTA al recuperar). Invariante: en todo momento RUTA es la vieja entera o la nueva entera, o falta RUTA y su .bak es la vieja
 * entera (corte entre los dos rename: recuperar_bak la devuelve a su sitio al arrancar, y también la propia secuencia si se la encuentra). */
static TarjetaCuentas cuentas;
void (*gos_tarjeta_traza)(int paso, const char* ruta);
static unsigned trozo_es; /* prueba: escribir en trozos de N bytes (0 = de una vez) */
void gos_tarjeta_trozo_es(unsigned n) { trozo_es = n; }
const TarjetaCuentas* gos_tarjeta_cuentas(void) { return &cuentas; }
const char* tarjeta_traza_nombre(int paso) {
    static const char* const N[] = {"volcado", "volcado-fin", "abrir-tmp", "escribir", "sync", "cerrar", "borrar-bak-viejo", "bak-a-ruta",
                                    "ruta-a-bak", "tmp-a-ruta", "borrar-bak", "hecho", "recuperado"};
    return paso >= 0 && paso < (int)(sizeof N / sizeof N[0]) ? N[paso] : "?";
}
static void traza(int paso, const char* ruta) {
    if (gos_tarjeta_traza) gos_tarjeta_traza(paso, ruta);
}

#if defined(__vita__) || defined(TARJETA_SECUENCIA_BAK)
static int existe(const char* ruta);
#if defined(__vita__)
#include <psp2/io/fcntl.h>
typedef SceUID EsFd;
static EsFd es_abrir(const char* r) { return sceIoOpen(r, SCE_O_WRONLY | SCE_O_CREAT | SCE_O_TRUNC, 0666); }
static int es_escribir(EsFd fd, const void* p, size_t n) { return sceIoWrite(fd, p, (SceSize)n); }
static int es_sync(EsFd fd) { return sceIoSyncByFd(fd, 0); }
static int es_cerrar(EsFd fd) { return sceIoClose(fd); }
static int es_borrar(const char* r) { return sceIoRemove(r); }
static int es_renombrar(const char* de, const char* a) { return sceIoRename(de, a); } /* no sobrescribe */
#else
typedef int EsFd;
static EsFd es_abrir(const char* r) { return open(r, O_WRONLY | O_CREAT | O_TRUNC | O_CLOEXEC, 0666); }
static int es_escribir(EsFd fd, const void* p, size_t n) { return (int)write(fd, p, n); }
static int es_sync(EsFd fd) { return fsync(fd); }
static int es_cerrar(EsFd fd) { return close(fd); }
static int es_borrar(const char* r) { return unlink(r); }
static int es_renombrar(const char* de, const char* a) { /* como sceIoRename: si el destino existe, falla */
    if (access(a, F_OK) == 0) {
        errno = EEXIST;
        return -1;
    }
    return rename(de, a);
}
#endif

static int es_mal(void) {
    if (errno == 0) errno = EIO;
    return -1;
}

static int escribir_bak(const char* ruta, const char* tmp, const char* bak, const u8* datos, size_t len) {
    size_t hecho = 0;
    EsFd fd;
    int habia;

    errno = 0;
    traza(TARJETA_TRAZA_ABRIR, tmp);
    if (falla(1) || (fd = es_abrir(tmp)) < 0) return es_mal();
    while (hecho < len) {
        size_t n = len - hecho;
        int w;
        if (trozo_es && n > trozo_es) n = trozo_es;
        traza(TARJETA_TRAZA_ESCRIBIR, tmp);
        if (falla(2) || (w = es_escribir(fd, datos + hecho, n)) <= 0) {
            es_cerrar(fd), es_borrar(tmp);
            return es_mal();
        }
        hecho += (size_t)w;
    }
    traza(TARJETA_TRAZA_SYNC, tmp);
    if (falla(4) || es_sync(fd) < 0) {
        es_cerrar(fd), es_borrar(tmp);
        return es_mal();
    }
    traza(TARJETA_TRAZA_CERRAR, tmp);
    if (falla(5) || es_cerrar(fd) < 0) {
        es_borrar(tmp);
        return es_mal();
    }
    habia = existe(ruta);
    if (existe(bak)) {
        if (habia) { /* un .bak viejo (un corte tras el segundo rename): la buena es RUTA */
            traza(TARJETA_TRAZA_BORRAR_BAK_VIEJO, bak);
            if (falla(6) || es_borrar(bak) < 0) {
                es_borrar(tmp);
                return es_mal();
            }
        } else { /* solo el .bak (un corte entre los dos rename sin recuperar): vuelve a su sitio antes de seguir */
            traza(TARJETA_TRAZA_BAK_A_RUTA, bak);
            if (falla(9) || es_renombrar(bak, ruta) < 0) {
                es_borrar(tmp);
                return es_mal();
            }
            cuentas.recuperados++;
            habia = 1;
        }
    }
    if (habia) {
        traza(TARJETA_TRAZA_RUTA_A_BAK, ruta);
        if (falla(7) || es_renombrar(ruta, bak) < 0) { /* RUTA sigue entera en su sitio */
            es_borrar(tmp);
            return es_mal();
        }
    }
    traza(TARJETA_TRAZA_TMP_A_RUTA, ruta);
    if (falla(3) || es_renombrar(tmp, ruta) < 0) {
        int e = errno;
        if (habia) es_renombrar(bak, ruta); /* la vieja, a su sitio */
        es_borrar(tmp);
        errno = e;
        return es_mal();
    }
    if (habia) {
        traza(TARJETA_TRAZA_BORRAR_BAK, bak);
        if (!falla(8)) es_borrar(bak); /* si no se puede, se queda un .bak viejo: lo quita la escritura siguiente */
    }
    traza(TARJETA_TRAZA_HECHO, ruta);
    return 0;
}

/* RKO (08/12/26 12:52) — T9.15 (R): fuera el .bak viejo de RUTA si lo hay (un corte tras «.tmp → RUTA» o un sceIoRemove que falló dejan RUTA buena
 * y un .bak con la versión anterior). Si RUTA se borra después (CARDDelete: RUTA → .deleted) con ese .bak al lado, recuperar_bak lo devolvía a su
 * sitio en el arranque siguiente: la partida borrada resucitaba, y en su versión VIEJA (build/t915/r/test_resucita.c). 0 bien, -1 si no se pudo. */
static int quitar_bak_viejo(const char* ruta) {
    size_t l = strlen(ruta);
    char* bak = malloc(l + 5);
    int rc = 0;
    if (bak == NULL) return -1;
    memcpy(bak, ruta, l), memcpy(bak + l, ".bak", 5);
    if (existe(bak)) {
        traza(TARJETA_TRAZA_BORRAR_BAK_VIEJO, bak);
        if (falla(6) || es_borrar(bak) < 0) rc = es_mal();
    }
    free(bak);
    return rc;
}
#endif

int tarjeta_escribir_atomico(const char* ruta, const void* datos, size_t len) {
    size_t lr = strlen(ruta);
    char* tmp = malloc(lr + 5);
    int e = 0, rc = -1;

    if (tmp == NULL) return -1;
    memcpy(tmp, ruta, lr), memcpy(tmp + lr, ".tmp", 5);
#if defined(__vita__) || defined(TARJETA_SECUENCIA_BAK)
    { /* RKO (08/12/26 11:28) — T9.15 (A): la secuencia .bak (arriba: escribir_bak) en vez de fopen/fwrite/fclose y los rename de newlib */
        char* bak = malloc(lr + 5);
        if (bak == NULL) goto fin;
        memcpy(bak, ruta, lr), memcpy(bak + lr, ".bak", 5);
        rc = escribir_bak(ruta, tmp, bak, (const u8*)datos, len);
        e = errno;
        free(bak);
        errno = e;
    }
#elif defined(_WIN32)
    {
        FILE* f = falla(1) ? NULL : fopen(tmp, "wb");
        if (f == NULL) goto fin;
        if (falla(2) || fwrite(datos, 1, len, f) != len || fflush(f) != 0) {
            e = errno;
            fclose(f);
            remove(tmp);
            errno = e;
            goto fin;
        }
        _commit(_fileno(f));
        if (fclose(f) != 0) {
            e = errno;
            remove(tmp);
            errno = e;
            goto fin;
        }
    }
    if (renombrar(tmp, ruta) != 0) {
        e = errno;
        remove(tmp);
        errno = e;
        goto fin;
    }
    rc = 0;
#else
    {
        int fd = falla(1) ? -1 : open(tmp, O_WRONLY | O_CREAT | O_TRUNC | O_CLOEXEC, 0666);
        const u8* p = datos;
        size_t hecho = 0;
        char* barra;

        if (fd < 0) goto fin;
        while (hecho < len) {
            ssize_t w = falla(2) ? -1 : write(fd, p + hecho, len - hecho);
            if (w < 0 && errno == EINTR) continue;
            if (w <= 0) {
                e = w < 0 ? errno : EIO;
                close(fd);
                unlink(tmp);
                errno = e;
                goto fin;
            }
            hecho += (size_t)w;
        }
        if (fsync(fd) != 0 || close(fd) != 0) {
            e = errno;
            unlink(tmp);
            errno = e;
            goto fin;
        }
        if (renombrar(tmp, ruta) != 0) {
            e = errno;
            unlink(tmp);
            errno = e;
            goto fin;
        }
        /* que el rename también llegue al disco: fsync de la carpeta (si no se puede, da igual: el fichero ya está entero) */
        barra = strrchr(tmp, '/');
        if (barra) {
            *barra = '\0';
            fd = open(tmp[0] ? tmp : "/", O_RDONLY | O_CLOEXEC);
        } else {
            fd = open(".", O_RDONLY | O_CLOEXEC);
        }
        if (fd >= 0) fsync(fd), close(fd);
        rc = 0;
    }
#endif
fin:
    free(tmp);
    if (rc == 0) cuentas.escritos++; /* RKO (08/12/26 11:28) — T9.15 (A): las cuentas (gos_tarjeta_cuentas; solo el host las ve) */
    else cuentas.errores++;
    return rc;
}

static int puede_escribir(const char* ruta) {
#if defined(__vita__)
    (void)ruta;
    return 1;
#elif defined(_WIN32)
    return _access(ruta, 2) == 0;
#else
    return access(ruta, W_OK) == 0;
#endif
}

static int crear_carpeta(const char* ruta) { /* mkdir -p */
    char p[1024];
    size_t i, l = strlen(ruta);

    if (l == 0 || l >= sizeof p) return -1;
    memcpy(p, ruta, l + 1);
    for (i = 1; i <= l; i++) {
        if (p[i] == '/' || p[i] == '\\' || p[i] == '\0') {
            char c = p[i];
            if (i > 0 && p[i - 1] == ':') continue; /* «ux0:» y «C:» */
            p[i] = '\0';
#if defined(_WIN32)
            if (CreateDirectoryA(p, NULL) == 0 && GetLastError() != ERROR_ALREADY_EXISTS) return -1;
#elif defined(__vita__)
            /* RKO (08/12/26 14:50) — T9.15 (orq): en la Vita, mkdir de un tramo que ya existe y es del sistema («ux0:data») da EACCES, no
             * EEXIST (PSTV, entrega 5, prod=1: «Permission denied» → sin tarjeta). Si el tramo ya es una carpeta, se sigue. */
            if (mkdir(p, 0777) != 0 && errno != EEXIST) {
                struct stat st;
                if (stat(p, &st) != 0 || !S_ISDIR(st.st_mode)) return -1;
            }
#else
            if (mkdir(p, 0777) != 0 && errno != EEXIST) return -1;
#endif
            p[i] = c;
        }
    }
    return 0;
}

int tarjeta_carpeta_defecto(char* out, size_t n) {
    int r;
#if defined(__vita__)
    /* RKO (08/12/26 12:59) — T9.15 (B): SCON4_TARJETA_RAIZ_PRUEBA (solo la pone el banco, pase TJ prod=1): el camino de producción entero
     * (crear_carpeta + fijar con omitir) en una carpeta de prueba, nunca en la de las partidas */
    const char* pr = getenv("SCON4_TARJETA_RAIZ_PRUEBA");
    r = pr && *pr ? snprintf(out, n, "%s/A", pr) : snprintf(out, n, "ux0:data/scon4/tarjeta/A");
#elif defined(_WIN32)
    const char* ad = getenv("APPDATA");
    if (ad == NULL || *ad == '\0') return -1;
    r = snprintf(out, n, "%s\\scon4\\tarjeta\\A", ad);
#else
    const char* x = getenv("XDG_DATA_HOME");
    const char* h = getenv("HOME");
    if (x && x[0] == '/') r = snprintf(out, n, "%s/scon4/tarjeta/A", x); /* la especificación XDG: una ruta relativa no vale */
    else if (h && *h) r = snprintf(out, n, "%s/.local/share/scon4/tarjeta/A", h);
    else return -1;
#endif
    return r < 0 || (size_t)r >= n ? -1 : 0;
}

static void aviso_es(const char* que, const char* ruta) {
    fprintf(stderr, "scon4: tarjeta: no se puede %s «%s»: %s; la partida sigue en la memoria del port (se reintenta en la siguiente "
                    "escritura y al salir)\n", que, ruta, strerror(errno));
}

static char* unir(const char* carpeta, const char* nombre) {
    size_t a = strlen(carpeta), b = strlen(nombre);
    char* r = malloc(a + b + 2);
    if (r == NULL) return NULL;
    memcpy(r, carpeta, a);
    r[a] = '/';
    memcpy(r + a + 1, nombre, b + 1);
    return r;
}

static int existe(const char* ruta) {
    FILE* f = fopen(ruta, "rb");
    if (f) fclose(f);
    return f != NULL;
}

static int ruta_en_uso(const char* ruta) {
    int i;
    for (i = 0; i < nvolc; i++)
        if (strcmp(volc[i].nombre, ruta) == 0) return 1;
    return existe(ruta);
}

static void volc_quitar(int i) {
    free(volc[i].nombre);
    volc[i] = volc[--nvolc];
}

static void volc_vaciar(void) {
    while (nvolc > 0) volc_quitar(nvolc - 1);
}

/* RKO (11/12/26 10:56) — T9.19 (C): volcar_gci partido en dos, con el mismo resultado: CAPTURAR (lo que se lee de la imagen: el directorio vigente y el
 * .gci de cada fichero, copias en malloc; rápido, en el hilo del juego) y VOLCAR LA CAPTURA (el FNV, los nombres, la escritura con la secuencia .bak y
 * los «.deleted»: todo lo de antes, sin tocar la imagen). En el PC se llaman seguidas (como antes); en la Vita, con el volcado diferido
 * (gos_tarjeta_diferir), la captura se hace al acabar la operación del CARD y el volcado en el hilo de E/S de la app. */
typedef struct TarjetaCaptura {
    int n;                       /* ficheros (−1: el directorio no se pudo leer; err dice por qué) */
    char err[160];
    struct {
        u8 dentry[TARJETA_DENTRY];
        u8* gci;                 /* NULL = su cadena de la FAT está rota */
        u32 gl;
    } f[TARJETA_MAX_FICHEROS];
    double t_us; /* RKO (11/12/26 12:51) — T9.19 (C2): cuándo se capturó (si sustituye a otra pendiente, la hora de aquella: la ventana más larga) */
} TarjetaCaptura;

static void captura_liberar(TarjetaCaptura* c) {
    int k;
    if (c == NULL) return;
    for (k = 0; k < c->n; k++) free(c->f[k].gci);
    free(c);
}

static TarjetaCaptura* capturar(const u8* img, u32 len) {
    TarjetaFichero fs[TARJETA_MAX_FICHEROS];
    TarjetaCaptura* c = malloc(sizeof *c);
    int k;

    if (c == NULL) return NULL;
    c->err[0] = 0;
    c->n = tarjeta_listar(img, len, fs, c->err, sizeof c->err);
    for (k = 0; k < c->n; k++) {
        memcpy(c->f[k].dentry, fs[k].dentry, TARJETA_DENTRY);
        c->f[k].gci = tarjeta_gci_de(img, len, &fs[k], &c->f[k].gl);
    }
    return c;
}

/* gci: el .gci de cada fichero cambiado y «.deleted» para los que ya no están. 0 si todo ha ido bien. */
static int volcar_captura(TarjetaCaptura* cap) {
    char nom[256];
    int n, i, k, ok = 1, visto[TARJETA_MAX_FICHEROS + 1];

    n = cap->n;
    if (n < 0) {
        fprintf(stderr, "scon4: tarjeta: %s: no se vuelca la carpeta (la imagen sigue en memoria)\n", cap->err);
        return -1;
    }
    memset(visto, 0, sizeof visto);
    for (k = 0; k < n; k++) {
        u8 id[38];
        u32 gl;
        u8* g;
        u64 h;

        memcpy(id, cap->f[k].dentry, 6), memcpy(id + 6, cap->f[k].dentry + 8, 32);
        for (i = 0; i < nvolc && memcmp(volc[i].id, id, 38) != 0; i++) {}
        if (i < nvolc) visto[i] = 1;
        g = cap->f[k].gci, gl = cap->f[k].gl, cap->f[k].gci = NULL; /* T9.19 (C): de la captura (se libera aquí, como antes) */
        if (g == NULL) {
            tarjeta_nombre_gci(cap->f[k].dentry, nom, sizeof nom);
            fprintf(stderr, "scon4: tarjeta: %s: su cadena de la FAT está rota; no se vuelca\n", nom);
            ok = 0;
            continue;
        }
        h = tarjeta_fnv(g, gl);
        if (i == nvolc) { /* fichero nuevo: el nombre de Dolphin; si ya existe, con «0» delante de «.gci» (FlushToFile de Dolphin) */
            char* ruta;
            int j;
            if (nvolc > TARJETA_MAX_FICHEROS) { /* no pasa: 127 entradas como mucho, y los que se van salen de la tabla */
                free(g);
                ok = 0;
                continue;
            }
            tarjeta_nombre_gci(cap->f[k].dentry, nom, sizeof nom);
            ruta = unir(destino, nom);
            for (j = 0; ruta && ruta_en_uso(ruta) && j < 100; j++) {
                size_t l = strlen(ruta);
                char* r2 = realloc(ruta, l + 2);
                if (r2 == NULL) break;
                ruta = r2;
                memmove(ruta + l - 3, ruta + l - 4, 5); /* «X.gci» → «X0.gci» */
                ruta[l - 4] = '0';
            }
            if (ruta == NULL || ruta_en_uso(ruta)) {
                fprintf(stderr, "scon4: tarjeta: %s: no hay un nombre libre en la carpeta; no se vuelca\n", nom);
                free(ruta), free(g);
                ok = 0;
                continue;
            }
            memcpy(volc[nvolc].id, id, 38);
            volc[nvolc].nombre = ruta;
            volc[nvolc].fnv = h ^ 1; /* distinto: se escribe ahora */
            visto[nvolc] = 1;
            nvolc++;
        }
        if (volc[i].fnv != h) {
            if (tarjeta_escribir_atomico(volc[i].nombre, g, gl) == 0) {
                volc[i].fnv = h;
                fprintf(stderr, "scon4: tarjeta: guardado %s\n", volc[i].nombre);
            } else {
                aviso_es("escribir", volc[i].nombre);
                ok = 0;
            }
        }
        free(g);
    }
    for (i = nvolc - 1; i >= 0; i--) { /* los que ya no están en el directorio: «.deleted», como Dolphin */
        size_t l;
        char* del;
        if (visto[i]) continue;
        l = strlen(volc[i].nombre);
        if ((del = malloc(l + 9)) == NULL) {
            ok = 0;
            continue;
        }
        memcpy(del, volc[i].nombre, l), memcpy(del + l, ".deleted", 9);
#if defined(__vita__) || defined(TARJETA_SECUENCIA_BAK)
        if (quitar_bak_viejo(volc[i].nombre) != 0) { /* T9.15 (R): antes de borrar, su .bak viejo (si no, resucita al arrancar) */
            aviso_es("borrar el .bak viejo de", volc[i].nombre);
            ok = 0;
            free(del);
            continue;
        }
#endif
        if (renombrar(volc[i].nombre, del) == 0 || errno == ENOENT) {
            fprintf(stderr, "scon4: tarjeta: borrado %s (queda como %s)\n", volc[i].nombre, del);
            visto[i] = visto[nvolc - 1];
            volc_quitar(i);
        } else {
            aviso_es("borrar (renombrar a .deleted)", volc[i].nombre);
            ok = 0;
        }
        free(del);
    }
    return ok ? 0 : -1;
}

static int volcar_gci(const u8* img, u32 len) { /* T9.19 (C): capturar + volcar la captura, seguidas (lo de siempre) */
    TarjetaCaptura* c = capturar(img, len);
    int rc;
    if (c == NULL) {
        fprintf(stderr, "scon4: tarjeta: sin memoria para el volcado (la imagen sigue en memoria)\n");
        return -1;
    }
    rc = volcar_captura(c);
    captura_liberar(c);
    return rc;
}

/* RKO (11/12/26 10:57) — T9.19 (C): EL VOLCADO DIFERIDO (os/tarjeta.h, gos_tarjeta_diferir; solo lo enciende la app de la Vita). Al acabar una operación
 * del CARD, el hilo del juego solo CAPTURA (≪ 1 ms) y la deja pendiente; el hilo de E/S de la app la VUELCA con la misma secuencia .tmp/sync/.bak.
 * Si llega otra captura antes de que la tome, la sustituye (cada captura es el estado entero de la tarjeta tras una operación completa: la
 * última basta). Antes de cualquier volcado síncrono (gos_tarjeta_volcar, el atexit) y al apagarlo, se espera a que no quede nada. Un volcado
 * fallido deja «reintentar»: la siguiente espera vuelve a poner sucia (como el camino síncrono, que la dejaba puesta). Estado de herramienta. */
static struct {
    void (*avisar)(void);       /* despierta al hilo de E/S (puede ser NULL: el hilo mira solo) */
    int on;                     /* cambia solo con el juego quieto (al arrancar y al cerrar la app) */
    int cerrojo;                /* giro corto: solo cambia punteros */
    TarjetaCaptura* pend;
    int trabajando, reintentar;
    TarjetaDiferidaCuentas c;
} dif;

static void dif_cerrar(void) {
    while (__atomic_exchange_n(&dif.cerrojo, 1, __ATOMIC_ACQUIRE)) {}
}
static void dif_abrir(void) { __atomic_store_n(&dif.cerrojo, 0, __ATOMIC_RELEASE); }
static double dif_us(void) {
    struct timespec ts;
    clock_gettime(CLOCK_MONOTONIC, &ts);
    return (double)ts.tv_sec * 1e6 + (double)ts.tv_nsec / 1e3;
}

int gos_tarjeta_diferida_trabajar(void) {
    TarjetaCaptura* c;
    double t0, ms, t_cap, t1;
    int rc;

    dif_cerrar();
    c = dif.pend, dif.pend = NULL;
    if (c) __atomic_store_n(&dif.trabajando, 1, __ATOMIC_SEQ_CST);
    dif_abrir();
    if (c == NULL) return 0;
    t0 = dif_us();
    t_cap = c->t_us; /* T9.19 (C2) */
    rc = volcar_captura(c);
    captura_liberar(c);
    t1 = dif_us();
    ms = (t1 - t0) / 1000.0;
    dif.c.volcadas++, dif.c.volcar_ms_suma += ms;
    if (ms > dif.c.volcar_ms_max) dif.c.volcar_ms_max = ms;
    ms = (t1 - t_cap) / 1000.0; /* RKO (11/12/26 12:52) — T9.19 (C2): la ventana captura → disco (R-4) */
    dif.c.disco_ms_suma += ms;
    if (ms > dif.c.disco_ms_max) dif.c.disco_ms_max = ms;
    if (rc != 0) dif.c.fallos++, __atomic_store_n(&dif.reintentar, 1, __ATOMIC_SEQ_CST);
    __atomic_store_n(&dif.trabajando, 0, __ATOMIC_SEQ_CST);
    return 1;
}

void gos_tarjeta_diferida_esperar(void) {
    for (;;) {
        int hay;
        dif_cerrar();
        hay = dif.pend != NULL;
        dif_abrir();
        if (!hay && !__atomic_load_n(&dif.trabajando, __ATOMIC_SEQ_CST)) break;
        if (hay && gos_tarjeta_diferida_trabajar()) continue; /* el hilo de E/S no la ha tomado: aquí mismo */
        {
            struct timespec ts = {0, 1000000L};
            nanosleep(&ts, NULL);
        }
    }
    if (__atomic_exchange_n(&dif.reintentar, 0, __ATOMIC_SEQ_CST)) sucia = 1;
}

void gos_tarjeta_diferir(void (*avisar)(void)) {
    if (avisar == NULL) {
        gos_tarjeta_diferida_esperar();
        dif.on = 0, dif.avisar = NULL;
        return;
    }
    dif.avisar = avisar, dif.on = 1;
}

const TarjetaDiferidaCuentas* gos_tarjeta_diferida_cuentas(void) { return &dif.c; }

static void volcar_diferido(void) {
    TarjetaCaptura *c, *viejo;
    u8* img;
    u32 len;
    double t0 = dif_us(), us;

    if ((img = gos_tarjeta_imagen(0, &len)) == NULL) return;
    if ((c = capturar(img, len)) == NULL) { /* sin memoria: lo de siempre */
        gos_tarjeta_volcar();
        return;
    }
    cuentas.volcados++;
    dif_cerrar();
    viejo = dif.pend;
    c->t_us = viejo ? viejo->t_us : t0; /* T9.19 (C2): la ventana empieza en la captura más vieja sin volcar */
    dif.pend = c;
    dif_abrir();
    if (viejo) captura_liberar(viejo), dif.c.sustituidas++;
    dif.c.capturas++;
    us = dif_us() - t0;
    dif.c.captura_us_suma += us;
    if (us > dif.c.captura_us_max) dif.c.captura_us_max = us;
    sucia = 0;
    en_curso = 0;
    if (dif.avisar) dif.avisar();
}

void gos_tarjeta_volcar(void) {
    u8* img;
    u32 len;
    int rc;

    if (dif.on) gos_tarjeta_diferida_esperar(); /* T9.19 (C): lo diferido antes (y su «reintentar») */
    if (!persiste || !sucia || (img = gos_tarjeta_imagen(0, &len)) == NULL) return;
    cuentas.volcados++;                          /* RKO (08/12/26 11:28) — T9.15 (A) */
    traza(TARJETA_TRAZA_VOLCADO, destino);       /* T9.15 (A): el banco mide de aquí a «volcado-fin» */
    if (modo == TARJETA_GCI) {
        rc = volcar_gci(img, len);
    } else {
        rc = tarjeta_escribir_atomico(destino, img, len);
        if (rc == 0) fprintf(stderr, "scon4: tarjeta: guardada %s\n", destino);
        else aviso_es("escribir", destino);
    }
    traza(TARJETA_TRAZA_VOLCADO_FIN, destino);
    if (rc == 0) sucia = 0;
    en_curso = 0; /* T8.7 (R): volcada a propósito (el reinicio en caliente: la imagen conservada es la que hay, a medias o no) */
}

int gos_tarjeta_persiste(void) { return persiste; }

void tarjeta_marcar_sucia(s32 chan) {
    if (chan == 0 && persiste) sucia = en_curso = 1;
}

/* RKO (08/12/26 11:28) — T9.15 (A): en la Vita, la E/S del volcado va en la pila del host (gos_host_call; fila 41: no en la pila de la corrutina del
 * juego, que está en la RAM de consola y es de 256 KiB). En el PC, como siempre (el PC no cambia). */
#if defined(__vita__)
#include "os/gos_host.h"
static void volcar_host(void* arg) {
    (void)arg;
    gos_tarjeta_volcar();
}
#define VOLCAR() gos_host_call(volcar_host, NULL)
static void volcar_diferido_host(void* arg) { /* T9.19 (C) */
    (void)arg;
    volcar_diferido();
}
static void esperar_host(void* arg) {
    (void)arg;
    gos_tarjeta_diferida_esperar();
}
#define VOLCAR_DIFERIDO() gos_host_call(volcar_diferido_host, NULL)
#define ESPERAR_DIFERIDO() gos_host_call(esperar_host, NULL)
#else
#define VOLCAR() gos_tarjeta_volcar()
#define VOLCAR_DIFERIDO() volcar_diferido()
#define ESPERAR_DIFERIDO() gos_tarjeta_diferida_esperar()
#endif

void tarjeta_operacion_acabada(s32 chan) {
    if (chan == 0) cuentas.operaciones++; /* T9.15 (A) */
    if (chan == 0 && persiste && sucia) {
        const double t0 = dif_us(); /* T9.19 (C): lo que se lleva del hilo del juego, en los dos caminos (para comparar el tirón) */
        double ms;
        if (dif.on && modo == TARJETA_GCI) VOLCAR_DIFERIDO(); /* T9.19 (C): solo capturar; vuelca el hilo de E/S */
        else VOLCAR();
        ms = (dif_us() - t0) / 1000.0;
        dif.c.juego_n++, dif.c.juego_ms_suma += ms;
        if (ms > dif.c.juego_ms_max) dif.c.juego_ms_max = ms;
    }
}

static void volcar_al_salir(void) {
    if (dif.on) ESPERAR_DIFERIDO(); /* T9.19 (C): lo diferido (operaciones completas) se vuelca siempre, antes de mirar «a medias» */
    if (persiste && sucia && en_curso) { /* T8.7 (R): a medias: en el disco se queda lo de la última operación completa */
        fprintf(stderr, "scon4: tarjeta: se sale con una escritura de la tarjeta a medias: no se vuelca (en «%s» queda lo de la última "
                        "operación completa)\n", destino);
        return;
    }
    if (persiste && sucia) VOLCAR();
}

const char* gos_tarjeta_clave(void) { return clave; }

/* la Vita deja «X.bak» si se corta entre los dos rename: vuelve a su sitio antes de cargar */
/* RKO (08/12/26 11:28) — T9.15 (A): con es_renombrar (sceIoRename; en el PC con -DTARJETA_SECUENCIA_BAK, el rename que no sobrescribe), falla(9) y la
 * traza/las cuentas de prueba */
static void recuperar_bak(const char* ruta) {
#if defined(__vita__) || defined(TARJETA_SECUENCIA_BAK)
    size_t l = strlen(ruta);
    char* bak = malloc(l + 5);
    if (bak == NULL) return;
    memcpy(bak, ruta, l), memcpy(bak + l, ".bak", 5);
    if (!existe(ruta) && existe(bak)) {
        traza(TARJETA_TRAZA_BAK_A_RUTA, bak);
        if (!falla(9) && es_renombrar(bak, ruta) == 0) {
            cuentas.recuperados++;
            traza(TARJETA_TRAZA_RECUPERADO, ruta);
            fprintf(stderr, "scon4: tarjeta: recuperado %s de su .bak\n", ruta);
        }
    } else if (existe(ruta)) {
        quitar_bak_viejo(ruta); /* RKO (08/12/26 12:52) — T9.15 (R): RUTA es la buena; un .bak viejo al lado resucitaría la partida si se borra */
    }
    free(bak);
#else
    (void)ruta;
#endif
}

static void recuperar_bak_carpeta(const char* carpeta) {
#if defined(__vita__) || defined(TARJETA_SECUENCIA_BAK)
    /* T9.15 (A): primero la lista y luego los rename (no se cambia la carpeta mientras se recorre) */
    DIR* dh = opendir(carpeta);
    struct dirent* de;
    char* rs[TARJETA_MAX_FICHEROS + 1];
    int n = 0, k;
    if (dh == NULL) return;
    while ((de = readdir(dh)) != NULL && n <= TARJETA_MAX_FICHEROS) {
        size_t l = strlen(de->d_name);
        if (l > 8 && strcasecmp(de->d_name + l - 8, ".gci.bak") == 0) {
            char* r = unir(carpeta, de->d_name);
            if (r) {
                r[strlen(r) - 4] = '\0';
                rs[n++] = r;
            }
        }
    }
    closedir(dh);
    for (k = 0; k < n; k++) {
        recuperar_bak(rs[k]);
        free(rs[k]);
    }
#else
    (void)carpeta;
#endif
}

/* RKO (17/11/26 15:18) — T8.7 (R): `omitir`, la carpeta por defecto (construir) */
static int fijar(int m, const char* arg, int omitir);
int gos_tarjeta_fijar(int m, const char* arg) { return fijar(m, arg, 0); }

static int fijar(int m, const char* arg, int omitir) {
    char err[512] = "";
    u8* img = NULL;
    u32 len = 0;
    u64 h;
    char** nombres = NULL;
    size_t nn = 0, k;
    static int atexit_puesto;
    static const char* const NOMBRES[] = {"no", "ninguna", "ref", "gci", "raw"};

    /* T8.7 (A): lo de la ejecución anterior (las pruebas llaman varias veces): lo pendiente se vuelca antes de soltar la imagen */
    volcar_al_salir();
    tarjeta_ranura_poner(0, TARJETA_VACIA, NULL, 0);
    tarjeta_ranura_poner(1, TARJETA_VACIA, NULL, 0);
    volc_vaciar();
    free(destino);
    destino = NULL;
    persiste = sucia = en_curso = 0;
    switch (m) {
    case TARJETA_NO:
    case TARJETA_NINGUNA:
        break;
    case TARJETA_REF:
        img = tarjeta_formatear(2043, 1, TARJETA_REF_FLASHID, TARJETA_REF_HORA, &len);
        break;
    case TARJETA_GCI:
        if (arg && puede_escribir(arg)) recuperar_bak_carpeta(arg);
        img = construir(arg, TARJETA_BLOQUES_GCI, &len, err, sizeof err, &nombres, &nn, omitir);
        break;
    case TARJETA_RAW:
        if (arg && puede_escribir(arg)) recuperar_bak(arg);
        img = tarjeta_leer_raw(arg, &len, err, sizeof err);
        break;
    default:
        fprintf(stderr, "scon4: SCON4_TARJETA: modo %d desconocido\n", m);
        return 2;
    }
    if (m >= TARJETA_REF) {
        if (img == NULL) {
            fprintf(stderr, "scon4: SCON4_TARJETA: %s\n", err[0] ? err : "sin memoria para la imagen");
            modo = TARJETA_NO;
            snprintf(clave, sizeof clave, "no");
            return 2;
        }
        tarjeta_ranura_poner(0, TARJETA_MEMORIA, img, len);
        h = tarjeta_fnv(img, len);
        snprintf(clave, sizeof clave, "fnv=%016llx", (unsigned long long)h);
        snprintf(descripcion, sizeof descripcion, "%s%s%s %u bloques fnv=%016llx", NOMBRES[m], arg ? ":" : "", arg ? arg : "",
                 len / TARJETA_BLOQUE - SISTEMA, (unsigned long long)h);
        /* T8.7 (A): gci: y raw: se vuelcan al host si se puede escribir (si no: solo lectura, lo de T8.6) */
        if (m == TARJETA_GCI || m == TARJETA_RAW) {
            if (!puede_escribir(arg)) {
                fprintf(stderr, "scon4: tarjeta: «%s» es de solo lectura: lo que guarde el juego se queda en memoria\n", arg);
            } else if ((destino = malloc(strlen(arg) + 1)) != NULL) {
                strcpy(destino, arg);
                persiste = 1;
                if (!atexit_puesto++) atexit(volcar_al_salir);
            }
        }
        /* el k-ésimo fichero del directorio salió del k-ésimo .gci: lo que hay ahora en el disco es lo de la imagen */
        if (persiste && m == TARJETA_GCI) {
            TarjetaFichero fs[TARJETA_MAX_FICHEROS];
            int nf = tarjeta_listar(img, len, fs, err, sizeof err), i;
            for (i = 0; i < nf && (size_t)i < nn; i++) {
                u32 gl;
                u8* g = tarjeta_gci_de(img, len, &fs[i], &gl);
                memcpy(volc[nvolc].id, fs[i].dentry, 6), memcpy(volc[nvolc].id + 6, fs[i].dentry + 8, 32);
                volc[nvolc].nombre = unir(arg, nombres[fs[i].slot]);
                volc[nvolc].fnv = g ? tarjeta_fnv(g, gl) : 0;
                if (volc[nvolc].nombre) nvolc++;
                free(g);
            }
        }
        free(img);
    } else {
        snprintf(descripcion, sizeof descripcion, "%s", NOMBRES[m]);
        snprintf(clave, sizeof clave, "%s", NOMBRES[m]);
    }
    for (k = 0; k < nn; k++) free(nombres[k]);
    free(nombres);
    modo = m;
    return 0;
}

int gos_tarjeta_entorno(void) {
    const char* v = getenv("SCON4_TARJETA");
    const char* c = getenv("SCON4_TARJETA_CORTE"); /* RKO (08/12/26 11:31) — T9.15 (B): los cortes de prueba (falla()) */

    gos_tarjeta_corte_es(c ? strtol(c, NULL, 10) : 0);
    if (v == NULL || *v == '\0' || strcmp(v, "no") == 0) return gos_tarjeta_fijar(TARJETA_NO, NULL);
    if (strcmp(v, "ninguna") == 0) return gos_tarjeta_fijar(TARJETA_NINGUNA, NULL);
    if (strcmp(v, "ref") == 0) return gos_tarjeta_fijar(TARJETA_REF, NULL);
    if (strncmp(v, "gci:", 4) == 0 && v[4]) return gos_tarjeta_fijar(TARJETA_GCI, v + 4);
    if (strncmp(v, "raw:", 4) == 0 && v[4]) return gos_tarjeta_fijar(TARJETA_RAW, v + 4);
    fprintf(stderr, "scon4: SCON4_TARJETA: «%s» no vale (no, ninguna, ref, gci:CARPETA o raw:RUTA)\n", v);
    return 2;
}

/* RKO (17/11/26 14:39) — T8.7 (A): la regla de encendido (decisión «Valores por defecto» de la ADR 007; como gos_sonido_arranque) */
int gos_tarjeta_arranque(int ventana_visible) {
    const char* v = getenv("SCON4_TARJETA");
    char carpeta[1024];

    if (v != NULL && *v != '\0') return gos_tarjeta_entorno();
    if (!ventana_visible) return gos_tarjeta_fijar(TARJETA_NO, NULL); /* pruebas, lockstep (su «ven» va con la oculta), escenarios */
    if (tarjeta_carpeta_defecto(carpeta, sizeof carpeta) != 0) {
        fprintf(stderr, "scon4: tarjeta: no hay carpeta por defecto (falta HOME o APPDATA): sin tarjeta (SCON4_TARJETA=gci:CARPETA)\n");
        return gos_tarjeta_fijar(TARJETA_NO, NULL);
    }
    /* T8.7 (R): al jugar, una carpeta que no se puede crear no impide jugar (como sin HOME): sin tarjeta y un aviso; y los .gci que no se
     * pueden cargar se saltan (construir, `omitir`) en vez de acabar con 2 sin que se vea nada en la ventana */
    if (crear_carpeta(carpeta) != 0) {
        fprintf(stderr, "scon4: tarjeta: no se puede crear la carpeta «%s»: %s: sin tarjeta (SCON4_TARJETA=gci:CARPETA)\n", carpeta,
                strerror(errno));
        return gos_tarjeta_fijar(TARJETA_NO, NULL);
    }
    return fijar(TARJETA_GCI, carpeta, 1);
}

/* RKO (12/12/26 07:51) — T10.8 (F10, red local; decisión del usuario del 12/12/26: los dos juegan con la tarjeta del que crea, en memoria, y
 * nadie escribe en disco). Contrato en os/tarjeta.h. */
void gos_tarjeta_sin_persistencia(void) {
    if (persiste) fprintf(stderr, "scon4: tarjeta: partida en red: lo que guarde el juego se queda en memoria (la tarjeta del disco no cambia)\n");
    volc_vaciar();
    free(destino);
    destino = NULL;
    persiste = sucia = en_curso = 0;
}

int gos_tarjeta_fijar_imagen(int m, const u8* img, u32 len) {
    static const char* const NOMBRES[] = {"no", "ninguna", "ref", "gci", "raw"};
    int r = fijar(TARJETA_NO, NULL, 0); /* suelta lo de antes, sin persistencia */
    u64 h;

    if (r != 0) return r;
    if (m < TARJETA_NO || m > TARJETA_RAW) {
        fprintf(stderr, "scon4: tarjeta de la red: modo %d desconocido\n", m);
        return 2;
    }
    if (m < TARJETA_REF) {
        snprintf(descripcion, sizeof descripcion, "red: %s", NOMBRES[m]);
        snprintf(clave, sizeof clave, "%s", NOMBRES[m]);
        modo = m;
        return 0;
    }
    if (img == NULL || tarjeta_ranura_poner(0, TARJETA_MEMORIA, img, len) != 0) {
        fprintf(stderr, "scon4: tarjeta de la red: imagen no válida (%u bytes)\n", len);
        return 2;
    }
    h = tarjeta_fnv(img, len);
    snprintf(clave, sizeof clave, "fnv=%016llx", (unsigned long long)h);
    snprintf(descripcion, sizeof descripcion, "red: %s %u bloques fnv=%016llx (en memoria, no se guarda)", NOMBRES[m],
             len / TARJETA_BLOQUE - SISTEMA, (unsigned long long)h);
    modo = m;
    return 0;
}
