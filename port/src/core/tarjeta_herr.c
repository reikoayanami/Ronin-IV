/* RKO (17/11/26 14:42) — T8.7 (B): `scon4-core tarjeta …`, la herramienta de las partidas (ADR 007, «Partidas», «Extras de la tarjeta» y
 * técnica 14; docs/f8/tarjeta.md §1.2 y §3). Su gemela independiente es tools/tarjeta.py (las mismas órdenes; la prueba compara los bytes):
 *   tarjeta listar RUTA                    una .raw o una carpeta GCI (la misma salida que `tarjeta.py listar` con nombres ASCII)
 *   tarjeta exportar ORIGEN DESTINO [--fichero NOMBRE] [--hora S | --hora-original]
 *                                          los ficheros de una .raw o de una carpeta GCI a la carpeta DESTINO, un .gci por fichero con el nombre
 *                                          de Dolphin; en el DEntry (+0x28) la hora REAL del host (segundos desde el 01/01/2000 en hora local,
 *                                          como el RTC de la consola: decisión 14), la dada (--hora) o la que tenía (--hora-original). Es el
 *                                          único sitio por el que la hora del host llega a un .gci: la simulación nunca la ve.
 *   tarjeta importar DESTINO GCI…          a una .raw (como CARDCreate: tarjeta_anadir_gci) o a una carpeta GCI (nombre de Dolphin)
 *   tarjeta convertir GCI ISO SALIDA       la partida de GNT4 de G4NJDA a SCON4 o al revés: juego, nombre, y el bloque 0 (comentario, banner e
 *                                          icono) de la versión de la ISO de destino, como lo escribe su juego (fn_8008D950: los 0x140 B de la
 *                                          cabecera del DOL, banner CI8 + paleta e icono CI8 + paleta desde fpack/cmn0000.fpk, cargados con el
 *                                          C del juego como `scon4-core fpk`); los datos, tal cual, y la suma propia (u32 de 0x3FFC) recalculada
 *   tarjeta crear-ref SALIDA [--bloques 59|251|1019|2043] [--ansi]   la tarjeta de referencia (= tools/tarjeta.py ref)
 * Todo lo que escribe va por tarjeta_escribir_atomico (temporal + rename). Nada de esto toca la simulación ni la tarjeta del juego: son
 * funciones puras sobre imágenes en memoria (port/src/os/tarjeta.c, A). No escribe nada que no se le pida; ninguna ruta por defecto.
 * Código: 0 bien, 1 error (fichero, formato, no cabe…), 2 uso. */
#include <dirent.h>
#include <errno.h>
#include <signal.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <strings.h>
#include <sys/mman.h>
#include <sys/stat.h>
#include <time.h>
#include <unistd.h>

#include "boot.h"
#include "game/sdk.h"
#include "game/slib.h"
#include "guestmem.h"
#include "os/gos.h"
#include "os/tarjeta.h"

extern gs32 lbl_80276D60; /* heap de HSD (como fpk_dump.c): SLIB_OSAlloc reserva de él */

#define B TARJETA_BLOQUE
#define SISTEMA 5u
#define EPOCA_2000 946684800LL
/* del DOL (las mismas direcciones en G4NJDA y SG4JDA; tools/tarjeta.py usa las mismas) */
#define DOL_NOMBRE 0x802017B0u   /* «NARUTO4_DATA_» / «SNARUTO4_DATA_» (+0x1C banner, +0x2C icono): fn_80089308, fn_80089374 */
#define DOL_CABECERA 0x8020BE90u /* los 0x140 B de la cabecera del fichero (el comentario en +0): fn_8008D950 */
#define FPK_CMN "fpack/cmn0000.fpk"
/* mapa de la RAM de consola para cargar los TPL con el C del juego (el de fpk_dump.c) */
#define H_HEAP_LO 0x80400000u
#define H_HEAP_HI 0x80C00000u
#define H_POOL_LO 0x80C00000u
#define H_POOL_SIZE 0x00080000u
#define H_BUF 0x80C80000u
#define H_BUF_MAX 0x10000u /* un TPL de los de la tarjeta (3680 y 1632 B) cabe de sobra; encima, una página de guarda */

static u16 rd16(const u8* p) { return (u16)((p[0] << 8) | p[1]); }
static u32 rd32(const u8* p) { return ((u32)rd16(p) << 16) | rd16(p + 2); }
static void be32(u8* p, u32 v) { p[0] = (u8)(v >> 24), p[1] = (u8)(v >> 16), p[2] = (u8)(v >> 8), p[3] = (u8)v; }

/* __CARDCheckSum (como tarjeta.c y tools/tarjeta.py) */
static void suma16(const u8* p, u32 len, u16* s, u16* si) {
    u16 a = 0, b = 0;
    for (u32 i = 0; i + 1 < len; i += 2) {
        u16 w = rd16(p + i);
        a = (u16)(a + w), b = (u16)(b + (u16)~w);
    }
    *s = a == 0xFFFF ? 0 : a;
    *si = b == 0xFFFF ? 0 : b;
}

static int es_gnt4(const u8* ent) {
    return memcmp(ent + 4, "DA", 2) == 0 && (memcmp(ent, "G4NJ", 4) == 0 || memcmp(ent, "SG4J", 4) == 0);
}
static int nombre_es(const u8* ent, const char* n) { return strncmp((const char*)ent + 8, n, 32) == 0 && strlen(n) <= 32; }
static int es_partida(const u8* ent) { return es_gnt4(ent) && (nombre_es(ent, "NARUTO4_DATA_sys") || nombre_es(ent, "SNARUTO4_DATA_sys")); }
/* lo que mira tools/tarjeta.py para la suma propia: un fichero de GNT4 cuyo nombre acaba en «_sys» */
static int termina_sys(const u8* ent) {
    size_t l = strnlen((const char*)ent + 8, 32);
    return es_gnt4(ent) && l >= 4 && memcmp(ent + 8 + l - 4, "_sys", 4) == 0;
}

/* la suma propia de la partida de GNT4 (fn_8008D480): u32 de 0x3FFC = suma de los bytes 0..0x3FFB. -1 si es demasiado corta */
static int suma_juego(const u8* d, u32 n) {
    u32 s = 0;
    if (n < 0x4000) return -1;
    for (u32 i = 0; i < 0x3FFC; i++) s += d[i];
    return s == rd32(d + 0x3FFC);
}
static const char* txt_suma(int v) { return v < 0 ? "None" : v ? "True" : "False"; }

/* --------------------------------------------------------------------------------------------- ficheros del host ---- */
static u8* leer_todo(const char* ruta, u32* n, char* err, size_t nerr) {
    FILE* f = fopen(ruta, "rb");
    long t = -1;
    u8* d;
    if (f == NULL || fseek(f, 0, SEEK_END) != 0 || (t = ftell(f)) < 0 || fseek(f, 0, SEEK_SET) != 0 || t > 0x01000000L) {
        if (t > 0x01000000L) snprintf(err, nerr, "%s: no se puede leer (demasiado grande)", ruta);
        else snprintf(err, nerr, "%s: no se puede leer: %s", ruta, strerror(errno));
        if (f) fclose(f);
        return NULL;
    }
    d = malloc(t ? (size_t)t : 1);
    if (d == NULL || fread(d, 1, (size_t)t, f) != (size_t)t) {
        snprintf(err, nerr, "%s: lectura corta", ruta);
        free(d);
        fclose(f);
        return NULL;
    }
    fclose(f);
    *n = (u32)t;
    return d;
}

/* un .gci válido de forma: 0x40 + bloques·0x2000, con la entrada ocupada */
static int gci_valido(const u8* g, u32 n, char* err, size_t nerr) {
    u32 nb = n >= TARJETA_DENTRY ? rd16(g + 0x38) : 0;
    if (nb == 0 || n != TARJETA_DENTRY + nb * B) {
        snprintf(err, nerr, "%u B no casan con la longitud de la entrada (%u bloques)", n, nb);
        return 0;
    }
    if (g[0] == 0xFF) {
        snprintf(err, nerr, "la entrada del .gci está vacía (juego 0xFF)");
        return 0;
    }
    return 1;
}

static int cmp_nombres(const void* a, const void* b) { return strcmp(*(char* const*)a, *(char* const*)b); }

/* los .gci de una carpeta en orden de nombre (bytes), como tarjeta_construir_gci; NULL con el motivo */
static char** gci_de_carpeta(const char* dir, size_t* n, char* err, size_t nerr) {
    DIR* dh = opendir(dir);
    struct dirent* de;
    char** v = NULL;
    size_t cap = 0;
    *n = 0;
    if (dh == NULL) {
        snprintf(err, nerr, "no se puede abrir la carpeta «%s»: %s", dir, strerror(errno));
        return NULL;
    }
    while ((de = readdir(dh)) != NULL) {
        size_t l = strlen(de->d_name);
        if (l < 4 || strcasecmp(de->d_name + l - 4, ".gci") != 0) continue;
        if (*n == cap) {
            char** w = realloc(v, (cap = cap ? cap * 2 : 16) * sizeof *v);
            if (w == NULL) break;
            v = w;
        }
        v[(*n)++] = strdup(de->d_name);
    }
    closedir(dh);
    if (v == NULL) v = calloc(1, sizeof *v);
    qsort(v, *n, sizeof *v, cmp_nombres);
    return v;
}
static void libera_nombres(char** v, size_t n) {
    for (size_t i = 0; i < n; i++) free(v[i]);
    free(v);
}

static int es_carpeta(const char* p) {
    struct stat st;
    return stat(p, &st) == 0 && S_ISDIR(st.st_mode);
}

static int crear_carpeta(const char* p) {
    char t[4096];
    snprintf(t, sizeof t, "%s/", p);
    for (char* q = t + 1; *q; q++) {
        if (*q != '/') continue;
        *q = 0;
        if (mkdir(t, 0755) != 0 && errno != EEXIST) return -1;
        *q = '/';
    }
    return 0;
}

static int escribir(const char* ruta, const void* d, size_t n) {
    if (tarjeta_escribir_atomico(ruta, d, n) != 0) {
        fprintf(stderr, "tarjeta: no se puede escribir %s: %s\n", ruta, strerror(errno));
        return -1;
    }
    return 0;
}

/* la hora del host para un .gci exportado: segundos desde el 01/01/2000 en hora LOCAL (como tools/tarjeta.py hora_host) */
static u32 hora_host(void) {
    time_t t = time(NULL);
    struct tm lt;
    localtime_r(&t, &lt);
    return (u32)((long long)timegm(&lt) - EPOCA_2000);
}

/* ------------------------------------------------------------------------------------------------------- listar ---- */
static int listar_raw(const char* ruta) {
    char err[512];
    u32 len = 0, total;
    u8* img = tarjeta_leer_raw(ruta, &len, err, sizeof err);
    TarjetaFichero f[TARJETA_MAX_FICHEROS];
    int n, ok_d[2], ok_f[2], malo = 0;
    s16 cd[2], cf[2];
    u16 s, si;

    if (img == NULL) return fprintf(stderr, "tarjeta: %s\n", err), 1;
    total = len / B;
    printf("# %s\n", ruta);
    s64 hora = (s64)(((u64)rd32(img + 12) << 32) | rd32(img + 16));
    u8 fid[12];
    tarjeta_flashid_de(img, fid);
    printf("bloques\t%u\nmegabits\t%u\n", total - SISTEMA, rd16(img + 0x22));
    if (rd16(img + 0x24) <= 1) printf("encode\t%s\n", rd16(img + 0x24) ? "Shift-JIS" : "ANSI");
    else printf("encode\t%u\n", rd16(img + 0x24));
    printf("hora\t%lld\nflashid\t", (long long)hora);
    for (int i = 0; i < 12; i++) printf("%02x", fid[i]);
    printf("\nbias\t%u\nidioma\t%u\ndtv\t%u\n", rd32(img + 20), rd32(img + 24), rd32(img + 28));
    for (int i = 0; i < 2; i++) {
        const u8* d = img + (1 + i) * B;
        const u8* t = img + (3 + i) * B;
        suma16(d, 0x1FFC, &s, &si);
        ok_d[i] = s == rd16(d + 0x1FFC) && si == rd16(d + 0x1FFE);
        cd[i] = (s16)rd16(d + 0x1FFA);
        suma16(t + 4, B - 4, &s, &si);
        ok_f[i] = s == rd16(t) && si == rd16(t + 2);
        cf[i] = (s16)rd16(t + 4);
    }
    n = tarjeta_listar(img, len, f, err, sizeof err);
    if (n >= 0) {
        int vf = ok_f[0] && ok_f[1] ? (cf[1] > cf[0]) : ok_f[1];
        const u8* fat = img + (3 + vf) * B;
        printf("codigos\t(%d, %d, %d, %d)\nlibres\t%u\nultimo\t%u\n", cd[0], cd[1], cf[0], cf[1], rd16(fat + 6), rd16(fat + 8));
        for (int i = 0; i < n; i++) {
            const u8* e = f[i].dentry;
            u32 gl = 0;
            u8* g = tarjeta_gci_de(img, len, &f[i], &gl);
            int sj = termina_sys(e) && g ? suma_juego(g + TARJETA_DENTRY, gl - TARJETA_DENTRY) : -1;
            printf("fichero\tslot=%u\tjuego=%.6s\tnombre=%.32s\tinicio=%u\tbloques=%u\thora=%u\tpermiso=%u\tsuma_juego=%s\n", f[i].slot,
                   (const char*)e, (const char*)e + 8, f[i].primero, f[i].bloques, rd32(e + 0x28), e[0x34], txt_suma(sj));
            if (g == NULL) printf("ERROR\t%.32s: la cadena de la FAT desde %u no tiene %u bloques\n", (const char*)e + 8, f[i].primero, f[i].bloques), malo = 1;
            else if (sj == 0) printf("ERROR\t%.32s: la suma propia de la partida no casa («セーブデータが壊れています»)\n", (const char*)e + 8), malo = 1;
            free(g);
        }
    } else {
        printf("ERROR\t%s\n", err);
        malo = 1;
    }
    suma16(img, 0x1FC, &s, &si);
    if (s != rd16(img + 0x1FC) || si != rd16(img + 0x1FE)) printf("ERROR\tcabecera: suma mal (BROKEN)\n"), malo = 1;
    if (rd16(img + 0x20) != 0) printf("ERROR\tcabecera: deviceID %u ≠ 0 (BROKEN)\n", rd16(img + 0x20)), malo = 1;
    if ((u32)rd16(img + 0x22) * 1024u * 1024u / 8u != len) printf("ERROR\tcabecera: tamaño %u Mbit no casa con la imagen (%u B) (BROKEN)\n", rd16(img + 0x22), len), malo = 1;
    for (int i = 0; i < 2; i++) {
        if (!ok_d[i]) printf("ERROR\tdirectorio %d: suma mal\n", i), malo = 1;
        if (!ok_f[i]) printf("ERROR\tFAT %d: suma mal\n", i), malo = 1;
    }
    free(img);
    return malo;
}

static int listar_carpeta(const char* dir) {
    char err[512];
    size_t n;
    char** v = gci_de_carpeta(dir, &n, err, sizeof err);
    int malo = 0;
    if (v == NULL) return fprintf(stderr, "tarjeta: %s\n", err), 1;
    printf("# %s\n", dir);
    for (size_t i = 0; i < n; i++) {
        char ruta[4096];
        u32 gl = 0;
        snprintf(ruta, sizeof ruta, "%s/%s", dir, v[i]);
        u8* g = leer_todo(ruta, &gl, err, sizeof err);
        if (g == NULL || !gci_valido(g, gl, err, sizeof err)) {
            printf("ERROR\t%s: %s\n", ruta, err);
            malo = 1;
            free(g);
            continue;
        }
        int sj = termina_sys(g) ? suma_juego(g + TARJETA_DENTRY, gl - TARJETA_DENTRY) : -1;
        printf("fichero\tfichero=%s\tjuego=%.6s\tnombre=%.32s\tbloques=%u\thora=%u\tsuma_juego=%s\n", v[i], (const char*)g, (const char*)g + 8,
               rd16(g + 0x38), rd32(g + 0x28), txt_suma(sj));
        if (sj == 0) printf("ERROR\t%s: la suma propia de la partida no casa\n", v[i]), malo = 1;
        free(g);
    }
    if (!malo) {
        u32 len;
        u8* img = tarjeta_construir_gci_n(dir, 2043, &len, err, sizeof err);
        if (img == NULL) printf("ERROR\t%s\n", err), malo = 1;
        free(img);
    }
    libera_nombres(v, n);
    return malo;
}

/* ----------------------------------------------------------------------------------------------------- exportar ---- */
typedef struct Gci {
    u8* d;
    u32 n;
} Gci;

/* los .gci de ORIGEN (.raw o carpeta), en el orden del directorio o de los nombres; -1 con un mensaje */
static int gcis_de(const char* origen, Gci** out, int* cuantos) {
    char err[512];
    *out = NULL, *cuantos = 0;
    if (es_carpeta(origen)) {
        size_t n;
        char** v = gci_de_carpeta(origen, &n, err, sizeof err);
        if (v == NULL) return fprintf(stderr, "tarjeta: %s\n", err), -1;
        *out = calloc(n ? n : 1, sizeof **out);
        for (size_t i = 0; i < n; i++) {
            char ruta[4096];
            Gci g = {0};
            snprintf(ruta, sizeof ruta, "%s/%s", origen, v[i]);
            g.d = leer_todo(ruta, &g.n, err, sizeof err);
            if (g.d == NULL || !gci_valido(g.d, g.n, err, sizeof err)) {
                fprintf(stderr, "tarjeta: %s: %s\n", ruta, err);
                free(g.d);
                libera_nombres(v, n);
                return -1;
            }
            (*out)[(*cuantos)++] = g;
        }
        libera_nombres(v, n);
        return 0;
    }
    u32 len;
    u8* img = tarjeta_leer_raw(origen, &len, err, sizeof err);
    TarjetaFichero f[TARJETA_MAX_FICHEROS];
    int n;
    if (img == NULL) return fprintf(stderr, "tarjeta: %s\n", err), -1;
    n = tarjeta_listar(img, len, f, err, sizeof err);
    if (n < 0) {
        free(img);
        return fprintf(stderr, "tarjeta: %s: %s\n", origen, err), -1;
    }
    *out = calloc(n ? (size_t)n : 1, sizeof **out);
    for (int i = 0; i < n; i++) {
        Gci g = {0};
        g.d = tarjeta_gci_de(img, len, &f[i], &g.n);
        if (g.d == NULL) {
            fprintf(stderr, "tarjeta: %s: %.32s: la cadena de la FAT desde %u no tiene %u bloques\n", origen, (const char*)f[i].dentry + 8,
                    f[i].primero, f[i].bloques);
            free(img);
            return -1;
        }
        (*out)[(*cuantos)++] = g;
    }
    free(img);
    return 0;
}
static void libera_gcis(Gci* g, int n) {
    for (int i = 0; i < n; i++) free(g[i].d);
    free(g);
}

static int exportar(int argc, char** argv) {
    const char *origen = NULL, *destino = NULL, *fichero = NULL;
    int original = 0, con_hora = 0, rc = 0, hechos = 0, n;
    u32 hora = 0;
    Gci* g;
    for (int i = 1; i < argc; i++) {
        if (strcmp(argv[i], "--fichero") == 0 && i + 1 < argc) fichero = argv[++i];
        else if (strcmp(argv[i], "--hora") == 0 && i + 1 < argc) hora = (u32)strtoul(argv[++i], NULL, 0), con_hora = 1;
        else if (strcmp(argv[i], "--hora-original") == 0) original = 1;
        else if (argv[i][0] == '-' && argv[i][1] == '-') return 2;
        else if (!origen) origen = argv[i];
        else if (!destino) destino = argv[i];
        else return 2;
    }
    if (!origen || !destino || (original && con_hora)) return 2;
    if (!original && !con_hora) hora = hora_host();
    if (gcis_de(origen, &g, &n) != 0) return 1;
    if (crear_carpeta(destino) != 0) {
        fprintf(stderr, "tarjeta: no se puede crear %s: %s\n", destino, strerror(errno));
        libera_gcis(g, n);
        return 1;
    }
    for (int i = 0; i < n && rc == 0; i++) {
        char nom[512], ruta[4096];
        tarjeta_nombre_gci(g[i].d, nom, sizeof nom);
        if (fichero && strncmp((const char*)g[i].d + 8, fichero, 32) != 0 && strcmp(nom, fichero) != 0) continue;
        if (!original) be32(g[i].d + 0x28, hora);
        snprintf(ruta, sizeof ruta, "%s/%s", destino, nom);
        if (escribir(ruta, g[i].d, g[i].n) != 0) rc = 1;
        else printf("%s\n", nom), hechos++;
    }
    if (rc == 0 && fichero && hechos == 0) fprintf(stderr, "tarjeta: %s: no hay ningún fichero «%s»\n", origen, fichero), rc = 1;
    libera_gcis(g, n);
    return rc;
}

/* ----------------------------------------------------------------------------------------------------- importar ---- */
static int importar(int argc, char** argv) {
    char err[512];
    const char* destino;
    int rc = 0;
    if (argc < 3) return 2;
    destino = argv[1];
    if (es_carpeta(destino)) {
        Gci* hay;
        int nh;
        if (gcis_de(destino, &hay, &nh) != 0) return 1;
        for (int k = 2; k < argc && rc == 0; k++) {
            u32 gl;
            u8* g = leer_todo(argv[k], &gl, err, sizeof err);
            if (g == NULL || !gci_valido(g, gl, err, sizeof err)) {
                fprintf(stderr, "tarjeta: %s: %s\n", argv[k], err);
                free(g);
                rc = 1;
                break;
            }
            for (int i = 0; i < nh && rc == 0; i++)
                if (memcmp(hay[i].d, g, 6) == 0 && strncmp((const char*)hay[i].d + 8, (const char*)g + 8, 32) == 0)
                    fprintf(stderr, "tarjeta: «%.32s» ya está en la carpeta\n", (const char*)g + 8), rc = 1;
            if (rc == 0) {
                char nom[512], ruta[4096];
                tarjeta_nombre_gci(g, nom, sizeof nom);
                snprintf(ruta, sizeof ruta, "%s/%s", destino, nom);
                if (escribir(ruta, g, gl) != 0) rc = 1;
                else printf("%s\n", ruta);
            }
            free(g);
        }
        libera_gcis(hay, nh);
        return rc;
    }
    u32 len;
    u8* img = tarjeta_leer_raw(destino, &len, err, sizeof err);
    if (img == NULL) return fprintf(stderr, "tarjeta: %s\n", err), 1;
    for (int k = 2; k < argc && rc == 0; k++) {
        u32 gl;
        u8* g = leer_todo(argv[k], &gl, err, sizeof err);
        if (g == NULL || tarjeta_anadir_gci(img, len, g, gl, err, sizeof err) != 0) fprintf(stderr, "tarjeta: %s: %s\n", argv[k], err), rc = 1;
        free(g);
    }
    if (rc == 0 && escribir(destino, img, len) != 0) rc = 1;
    free(img);
    return rc;
}

/* ---------------------------------------------------------------------------------------------------- convertir ---- */
/* Un .fpk del disco que el C del juego carga sin comprobar nada: se mira antes la tabla cruda (como fpk_dump.c) y, si aun así el descompresor
 * se saliera del búfer, cae en la página de guarda y la orden acaba con un mensaje. */
static void conv_caida(int sig) {
    static const char m[] = "tarjeta: convertir: el .fpk del disco está dañado (el C del juego se sale del búfer)\n";
    (void)sig;
    if (write(2, m, sizeof m - 1) < 0) {}
    _exit(1);
}

static void preparar_ram(void) {
    void* lo = OSInitAlloc(gmem_host(H_HEAP_LO), gmem_host(H_HEAP_HI), 1);
    lbl_80276D60.v = OSCreateHeap(lo, gmem_host(H_HEAP_HI));
    lbl_80276FF8.v = 0;
    M_Init((MHeap*)lbl_80222BA8, gmem_host(H_POOL_LO), H_POOL_SIZE);
    FdbManager* fdb = &lbl_80222A50;
    fdb->list.owner = FDB_END;
    DP_SET(fdb->list.prev, &fdb->list);
    DP_SET(fdb->list.next, &fdb->list);
    FPACK_Init(0);
    FPACK_Init(1);
}

/* un fichero de fpack/cmn0000.fpk de la ISO montada, con el C del juego, en H_BUF; su tamaño o 0 con el motivo */
static u32 cargar_tpl(const char* nombre, char* err, size_t nerr) {
    DVDFileInfo fi;
    FpkHeader h;
    FpkEntry e;
    int hay = 0;
    if (!DVDOpen((char*)FPK_CMN, &fi) || fi.length < sizeof h || DVDReadPrio(&fi, (void*)&h, sizeof h, 0, 2) != (s32)sizeof h ||
        h.count < 1 || h.count > 0x4000 || h.entries != sizeof h || sizeof h + (u32)h.count * sizeof e > fi.length) {
        snprintf(err, nerr, "%s: no está o su cabecera está dañada", FPK_CMN);
        return 0;
    }
    for (int j = 0; j < h.count && !hay; j++) {
        if (DVDReadPrio(&fi, (void*)&e, sizeof e, (s32)(sizeof h + (u32)j * sizeof e), 2) != (s32)sizeof e) break;
        if (e.offset != 0 && strncmp(e.name, nombre, sizeof e.name) == 0) hay = 1;
    }
    if (!hay) {
        snprintf(err, nerr, "%s no tiene %s", FPK_CMN, nombre);
        return 0;
    }
    if (e.offset > fi.length || e.csize > fi.length - e.offset || e.size == 0 || e.size > H_BUF_MAX - 0x20) {
        snprintf(err, nerr, "%s: %s dañado o demasiado grande (%u B)", FPK_CMN, nombre, e.size);
        return 0;
    }
    if (FPACK_OpenHead((char*)FPK_CMN, 1) != 1) {
        snprintf(err, nerr, "FPACK_OpenHead no abre %s", FPK_CMN);
        return 0;
    }
    u32 n = FPACK_Load((char*)nombre, gmem_host(H_BUF));
    FPACK_Close(1);
    if (n != ((e.size + 0x1Fu) & ~0x1Fu)) {
        snprintf(err, nerr, "%s: %s: FPACK_Load da %u B y se esperaban %u", FPK_CMN, nombre, n, e.size);
        return 0;
    }
    return e.size;
}

/* téxeles y paleta de un TPL CI8 ancho×alto con paleta de 256 RGB5A3 (lo que copia fn_8008D950) a dst (ancho·alto + 0x200 B) */
static int tpl_ci8(const u8* d, u32 n, u32 ancho, u32 alto, u8* dst, char* err, size_t nerr, const char* que) {
    u32 tabla, th, ph, dt, dp;
    if (n < 12 || rd32(d) != 0x0020AF30 || rd32(d + 4) < 1 || (tabla = rd32(d + 8)) > n - 8) goto mal;
    th = rd32(d + tabla), ph = rd32(d + tabla + 4);
    if (th > n - 12 || ph == 0 || ph > n - 12) goto mal;
    dt = rd32(d + th + 8), dp = rd32(d + ph + 8);
    if (rd16(d + th + 2) != ancho || rd16(d + th) != alto || rd32(d + th + 4) != 9 || rd16(d + ph) != 256 || rd32(d + ph + 4) != 2 ||
        dt > n || ancho * alto > n - dt || dp > n || 0x200 > n - dp)
        goto mal;
    memcpy(dst, d + dt, ancho * alto);
    memcpy(dst + ancho * alto, d + dp, 0x200);
    return 0;
mal:
    snprintf(err, nerr, "%s: no es un TPL CI8 %u×%u con 256 colores RGB5A3", que, ancho, alto);
    return -1;
}

static int convertir(int argc, char** argv) {
    char err[512], nombre[40], tpl[2][16];
    u32 gl;
    u8 *g, *datos;
    BootState bs;
    struct sigaction sa;
    if (argc != 4) return 2;
    g = leer_todo(argv[1], &gl, err, sizeof err);
    if (g == NULL) return fprintf(stderr, "tarjeta: %s\n", err), 1;
    if (gl < TARJETA_DENTRY || !es_partida(g)) {
        fprintf(stderr, "tarjeta: %s: no es una partida de GNT4 (DA-G4NJ-NARUTO4_DATA_sys o DA-SG4J-SNARUTO4_DATA_sys)\n", argv[1]);
        return free(g), 1;
    }
    if (rd16(g + 0x38) != 2 || gl != TARJETA_DENTRY + 2 * B) {
        fprintf(stderr, "tarjeta: %s: la partida de GNT4 tiene 2 bloques\n", argv[1]);
        return free(g), 1;
    }
    if (suma_juego(g + TARJETA_DENTRY, 2 * B) != 1) {
        fprintf(stderr, "tarjeta: %s: la suma propia de la partida no casa (partida dañada): no la convierto\n", argv[1]);
        return free(g), 1;
    }
    /* la versión de destino: el DOL y el disco de la ISO, con el SO del port (como `scon4-core fpk`) */
    if (access(argv[2], R_OK) != 0) {
        fprintf(stderr, "tarjeta: no se puede leer la ISO %s: %s\n", argv[2], strerror(errno));
        return free(g), 1;
    }
    if (gmem_init() != 0 || boot_from_iso(argv[2], &bs) != 0 || gos_dvd_mount(argv[2]) != 0) return free(g), 1;
    const u8* id = gmem_host(0x80000000u); /* el ID del disco que deja el IPL (DVDDiskID) */
    if (bs.dol.variant == DOL_UNKNOWN || !es_gnt4(id)) {
        fprintf(stderr, "tarjeta: %s no es G4NJDA ni SG4JDA\n", argv[2]);
        return free(g), 1;
    }
    if (memcmp(g, id, 6) == 0) {
        fprintf(stderr, "tarjeta: la partida ya es de %.6s\n", (const char*)id);
        return free(g), 1;
    }
    const char* base = (const char*)gmem_host(DOL_NOMBRE);
    snprintf(nombre, sizeof nombre, "%.16ssys", base);
    memcpy(tpl[0], base + 0x1C, 16), tpl[0][15] = 0;
    memcpy(tpl[1], base + 0x2C, 16), tpl[1][15] = 0;
    if (strcmp(nombre, "NARUTO4_DATA_sys") != 0 && strcmp(nombre, "SNARUTO4_DATA_sys") != 0) {
        fprintf(stderr, "tarjeta: el DOL de %s da el nombre «%s»\n", argv[2], nombre);
        return free(g), 1;
    }
    datos = calloc(1, 2 * B);
    memcpy(datos, gmem_host(DOL_CABECERA), 0x140);
    /* página de guarda encima del búfer de carga y la RAM del C del juego */
    if (mprotect(gmem_host(H_BUF + H_BUF_MAX), 0x1000, PROT_NONE) != 0) {
        fprintf(stderr, "tarjeta: no se puede poner la página de guarda: %s\n", strerror(errno));
        return free(g), free(datos), 1;
    }
    memset(&sa, 0, sizeof sa);
    sa.sa_handler = conv_caida;
    sigaction(SIGSEGV, &sa, NULL);
    sigaction(SIGBUS, &sa, NULL);
    preparar_ram();
    for (int k = 0; k < 2; k++) {
        u32 n = cargar_tpl(tpl[k], err, sizeof err);
        u32 ancho = k ? 32 : 96, alto = 32;
        if (n == 0 || tpl_ci8(gmem_host(H_BUF), n, ancho, alto, datos + (k ? 0xFC0 : 0x1C0), err, sizeof err, tpl[k]) != 0) {
            fprintf(stderr, "tarjeta: %s: %s\n", argv[2], err);
            return free(g), free(datos), 1;
        }
    }
    memcpy(datos + B, g + TARJETA_DENTRY + B, B);
    u32 s = 0;
    for (u32 i = 0; i < 0x3FFC; i++) s += datos[i];
    be32(datos + 0x3FFC, s);
    memcpy(g, id, 6); /* juego y compañía */
    memset(g + 8, 0, 32);
    memcpy(g + 8, nombre, strlen(nombre));
    memcpy(g + TARJETA_DENTRY, datos, 2 * B);
    free(datos);
    char ruta[4096], nom[512];
    if (es_carpeta(argv[3])) {
        tarjeta_nombre_gci(g, nom, sizeof nom);
        snprintf(ruta, sizeof ruta, "%s/%s", argv[3], nom);
    } else {
        snprintf(ruta, sizeof ruta, "%s", argv[3]);
    }
    int rc = escribir(ruta, g, gl) != 0;
    if (!rc) printf("%s\n", ruta);
    free(g);
    return rc;
}

/* ---------------------------------------------------------------------------------------------------- crear-ref ---- */
static int crear_ref(int argc, char** argv) {
    const char* sal = NULL;
    u32 bloques = 2043, len;
    u16 enc = 1;
    for (int i = 1; i < argc; i++) {
        if (strcmp(argv[i], "--bloques") == 0 && i + 1 < argc) bloques = (u32)strtoul(argv[++i], NULL, 10);
        else if (strcmp(argv[i], "--ansi") == 0) enc = 0;
        else if (argv[i][0] == '-' && argv[i][1] == '-') return 2;
        else if (!sal) sal = argv[i];
        else return 2;
    }
    if (!sal) return 2;
    u8* img = tarjeta_formatear(bloques, enc, TARJETA_REF_FLASHID, TARJETA_REF_HORA, &len);
    if (img == NULL) return fprintf(stderr, "tarjeta: --bloques %u: 59, 251, 1019 o 2043\n", bloques), 2;
    int rc = escribir(sal, img, len) != 0;
    free(img);
    return rc;
}

static int uso(void) {
    fprintf(stderr, "uso: scon4-core tarjeta listar RUTA                                (.raw o carpeta GCI)\n"
                    "     scon4-core tarjeta exportar ORIGEN DESTINO [--fichero NOMBRE] [--hora S | --hora-original]\n"
                    "     scon4-core tarjeta importar DESTINO GCI…                      (DESTINO: .raw o carpeta GCI)\n"
                    "     scon4-core tarjeta convertir GCI ISO_DESTINO SALIDA           (G4NJDA ↔ SCON4; SALIDA: .gci o carpeta)\n"
                    "     scon4-core tarjeta crear-ref SALIDA [--bloques 59|251|1019|2043] [--ansi]\n");
    return 2;
}

int scon4_tarjeta_main(int argc, char** argv) {
    int rc;
    if (argc < 2) return uso();
    if (strcmp(argv[1], "listar") == 0 && argc == 3) return es_carpeta(argv[2]) ? listar_carpeta(argv[2]) : listar_raw(argv[2]);
    if (strcmp(argv[1], "exportar") == 0) rc = exportar(argc - 1, argv + 1);
    else if (strcmp(argv[1], "importar") == 0) rc = importar(argc - 1, argv + 1);
    else if (strcmp(argv[1], "convertir") == 0) rc = convertir(argc - 1, argv + 1);
    else if (strcmp(argv[1], "crear-ref") == 0) rc = crear_ref(argc - 1, argv + 1);
    else return uso();
    return rc == 2 ? uso() : rc;
}
