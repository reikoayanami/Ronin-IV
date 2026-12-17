/* RKO (13/11/26 22:17) — T7.24b (A): `scon4-core fpk` (alias `fpk-dump`), la otra mitad del hito L1 de F6: listar y extraer los .fpk
 * del disco con el C del port, el mismo que corre el juego, sin reimplementar el formato:
 *   - el disco es el DVD del port (port/src/os/dvd.c) sobre la ISO, montado como en `boot`, y la RAM de consola la deja
 *     boot_from_iso (DOL de G4NJDA o SG4JDA: las variables del DOL, como la extensión ".fpk" de strmfe, salen de ahí);
 *   - cada .fpk se abre con FPACK_OpenHead (modo 1: solo la cabecera, en el pool lbl_80222BA8) y cada fichero se carga con
 *     FPACK_Load (F_LoadSize del trozo comprimido a un temporal de SLIB_OSAlloc + LZS_Encode, el descompresor), todo de
 *     src/game/slib_pack.c y slib_file.c; aquí solo se recorre la tabla, se calcula el FNV-1a y se escribe.
 * Lo único que se lee «a mano» es la cabecera cruda (con DVDReadPrio y las mismas FpkHeader/FpkEntry de game/slib.h) para
 * rechazar un .fpk dañado ANTES de dárselo al juego, que no comprueba nada. Si aun así el descompresor se sale del búfer (un
 * flujo LZS sin marca de fin escribe sin parar) da en una página de guarda (PROT_NONE) justo encima, por debajo de FST y bi2:
 * SIGSEGV en el acto, también con la RAM de consola en un array (GMEM_BASE_VARIABLE), donde detrás no hay nada que falle. Con
 * eso, o si el juego se para (GUEST_CRASH), se informa del fichero, se rehace la RAM y se sigue.
 * Salida (TSV estable, una cabecera con '#'):
 *   fpk ISO                          → «fpk  bytes  ficheros» por cada .fpk del FST, en su orden
 *   fpk ISO RUTA.fpk | --todos       → «fpk  nombre  comprimido  tamaño  fnv1a» por fichero (tamaños en decimal; fnv1a de
 *                                       32 bits del contenido descomprimido en 8 cifras hex, como tools/fpk_ref.py)
 *                                       Los nombres van en bytes, como en el disco, salvo los que no son ASCII imprimible (los
 *                                       hay en Shift-JIS: «gar/旧/4201.txg»), el tabulador y '\', que salen como \xHH
 *                                       (RKO (13/11/26 22:26) — T7.24b (A)): la salida es ASCII y estable, y se deshace.
 *   --extraer DIR                    → escribe cada fichero en DIR/NOMBRE (con --todos, en DIR/RUTA-sin-.fpk/NOMBRE; los dos con
 *                                       el mismo \xHH de la salida); se niega a
 *                                       escribir dentro de un repositorio git salvo bajo su build/ (los datos del juego no se versionan)
 * Resumen y errores, a stderr. Código: 0 todo bien, 1 algún error (ISO, ruta, .fpk dañado, escritura), 2 uso. */
#include <errno.h>
#include <limits.h>
#include <setjmp.h>
#include <signal.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <strings.h>
#include <sys/mman.h>
#include <sys/stat.h>
#include <unistd.h>

#include "boot.h"
#include "game/sdk.h"
#include "game/slib.h"
#include "guestmem.h"
#include "os/gos.h"

extern gs32 lbl_80276D60; /* heap de HSD (OSHeapHandle; game/initialize.c): SLIB_OSAlloc reserva de él */

/* Mapa de la RAM de consola en esta orden (el DOL y su bss acaban por debajo de 0x80400000; FST y bi2, arriba del todo) */
#define FPK_HEAP_LO 0x80400000u  /* heap del SO (HSD): temporal comprimido de FPACK_Load (8 MiB) */
#define FPK_HEAP_HI 0x80C00000u
#define FPK_POOL_LO 0x80C00000u  /* pool lbl_80222BA8: cabeceras de FPACK_OpenHead (modo 1) */
#define FPK_POOL_SIZE 0x00080000u
#define FPK_BUF_LO 0x80C80000u   /* destino de FPACK_Load, hasta FST/bi2 (~11 MiB) */
/* RKO (13/11/26 22:55) — T7.24b (R): la tabla entera va al pool (FPACK_OpenHead, modo 1); con 0x10000 entradas (2 MiB) no cabía
 * en sus 512 KiB y cada entrada acababa en un GUEST_CRASH dentro de FPACK_OpenHead. Con la mitad del pool sobra (el mayor del
 * disco tiene 231). */
#define FPK_MAX_ENTRADAS ((int)(FPK_POOL_SIZE / 2 / 0x20))

typedef struct Fpk {
    const char* extraer; /* NULL o DIR */
    int todos;
    u32 buf_cap;         /* bytes de FPK_BUF_LO a FST/bi2 */
    int n_fpk, n_fich, n_sin, n_err;
} Fpk;

/* para volver de una caída del C del juego dentro de FPACK_Load (solo esta orden; el juego no lo ve) */
static sigjmp_buf fpk_salto;
/* RKO (13/11/26 22:55) — T7.24b (R): el salto solo vale mientras corre el C del juego (FPACK_OpenHead y FPACK_Load). Fuera de
 * ahí (el listado, la extracción, stdio, un fallo del propio host) fpk_salto está sin armar o es de un marco ya muerto: la señal
 * sigue su curso normal (SIG_DFL), como sin esta orden. */
static volatile sig_atomic_t fpk_armado;

static void fpk_caida(int sig) {
    if (!fpk_armado) {
        signal(sig, SIG_DFL);
        raise(sig);
        return;
    }
    fpk_armado = 0;
    siglongjmp(fpk_salto, sig);
}

static u32 fnv1a(const u8* p, u32 n) {
    u32 h = 0x811C9DC5u;
    while (n--) h = (h ^ *p++) * 0x01000193u;
    return h;
}

/* bytes → texto ASCII estable: lo que no es imprimible (< 0x21 o > 0x7E) y '\' salen como \xHH */
static void escapar(char* out, size_t cap, const char* in) {
    size_t o = 0;
    for (const unsigned char* p = (const unsigned char*)in; *p && o + 5 < cap; p++) {
        if (*p < 0x21 || *p > 0x7E || *p == '\\') o += (size_t)snprintf(out + o, cap - o, "\\x%02X", *p);
        else out[o++] = (char)*p;
    }
    out[o] = 0;
}

static int termina_en_fpk(const char* p) {
    size_t n = strlen(p);
    return n > 4 && strcasecmp(p + n - 4, ".fpk") == 0;
}

/* La RAM que necesita el C del juego, como en port/tests/test_slib_pack.c: heap del SO (HSD), pool, FDB vacía (F_LoadSize va al
 * DVD) y un solo hueco de paquete. Se rehace entera tras una caída. */
static void preparar_ram(void) {
    void* lo = OSInitAlloc(gmem_host(FPK_HEAP_LO), gmem_host(FPK_HEAP_HI), 1);
    lbl_80276D60.v = OSCreateHeap(lo, gmem_host(FPK_HEAP_HI));
    lbl_80276FF8.v = 0;
    M_Init((MHeap*)lbl_80222BA8, gmem_host(FPK_POOL_LO), FPK_POOL_SIZE);
    FdbManager* fdb = &lbl_80222A50;
    fdb->list.owner = FDB_END;
    DP_SET(fdb->list.prev, &fdb->list);
    DP_SET(fdb->list.next, &fdb->list);
    FPACK_Init(0);
    FPACK_Init(1);
}

/* Cabecera y tabla crudas con el DVD del port. Devuelve la tabla (malloc; FpkHeader + count × FpkEntry) o NULL con el motivo
 * en `motivo`. Comprueba lo que el juego da por hecho: la tabla en 0x10 (FPACK_OpenHead carga desde 0 con ese supuesto), cada
 * trozo dentro del fichero, nombres terminados y tamaños que caben en el mapa de arriba. */
#define FALLA(...)                              \
    do {                                        \
        snprintf(motivo, mlen, __VA_ARGS__);    \
        return NULL;                            \
    } while (0)
static FpkHeader* leer_cabecera(const char* ruta, const Fpk* f, char* motivo, size_t mlen) {
    DVDFileInfo fi;
    FpkHeader h;
    if (!DVDOpen((char*)ruta, &fi)) FALLA("no está en el disco");
    if (fi.length < sizeof(FpkHeader)) FALLA("demasiado corto para un .fpk (%u B)", fi.length);
    if (DVDReadPrio(&fi, (void*)&h, sizeof h, 0, 2) != (s32)sizeof h) FALLA("no se puede leer de la ISO");
    if (h.count < 0 || h.count > FPK_MAX_ENTRADAS)
        FALLA(".fpk dañado: %d entradas", h.count);
    if (h.entries != sizeof(FpkHeader))
        FALLA(".fpk dañado: tabla en 0x%x (el juego la espera en 0x10)", h.entries);
    u32 tam = (u32)sizeof(FpkHeader) + (u32)h.count * (u32)sizeof(FpkEntry);
    if (tam > fi.length) FALLA(".fpk dañado: la tabla (%d entradas) se sale del fichero", h.count);
    FpkHeader* t = (FpkHeader*)malloc(tam);
    if (!t) FALLA("sin memoria");
    if (DVDReadPrio(&fi, (void*)t, (s32)tam, 0, 2) != (s32)tam) {
        free((void*)t);
        FALLA("no se puede leer de la ISO");
    }
    FpkEntry* e = (FpkEntry*)(t + 1);
    for (int j = 0; j < h.count; j++) {
        const char* que = NULL;
        if (memchr(e[j].name, 0, sizeof e[j].name) == NULL) que = "nombre sin terminar";
        else if (e[j].name[0] == 0) que = "nombre vacío";
        else if (e[j].offset != 0 && (e[j].offset > fi.length || e[j].csize > fi.length - e[j].offset))
            que = "datos fuera del fichero";
        else if (e[j].size > f->buf_cap) que = "demasiado grande para la RAM de consola de esta orden";
        else if (e[j].csize + 0x10000u > FPK_HEAP_HI - FPK_HEAP_LO) que = "trozo comprimido demasiado grande para el heap de esta orden";
        if (que) {
            snprintf(motivo, mlen, ".fpk dañado: entrada %d (%.16s): %s", j, e[j].name, que);
            free((void*)t);
            return NULL;
        }
    }
    return t;
}
#undef FALLA

/* RKO (11/12/26 19:23) — T10.2 (F10): en Windows, «C:/…» también es absoluta (y la unidad no se crea); las rutas van con «/» (realpath de
 * port/src/win32 ya las da así; la de getcwd se pasa a «/» abajo) */
#if defined(_WIN32)
#define FPK_ABSOLUTA(d) ((d)[0] == '/' || ((d)[0] && (d)[1] == ':' && ((d)[2] == '/' || (d)[2] == '\\')))
#define FPK_RAIZ(d) ((d)[0] && (d)[1] == ':' ? 3 : 1)
#else
#define FPK_ABSOLUTA(d) ((d)[0] == '/')
#define FPK_RAIZ(d) 1
#endif

static int mkdir_p(char* ruta) { /* crea los directorios de `ruta` (sin el último componente si termina sin '/') */
    for (char* p = ruta + FPK_RAIZ(ruta); *p; p++) {
        if (*p != '/') continue;
        *p = 0;
        int r = mkdir(ruta, 0755);
        *p = '/';
        if (r != 0 && errno != EEXIST) return -1;
    }
    return 0;
}

/* ¿se puede extraer en DIR? Nunca dentro de un repositorio git salvo bajo su build/ (CLAUDE.md: nada del juego se versiona). */
static int destino_valido(const char* dir) {
    char abs[PATH_MAX], real[PATH_MAX], sube[PATH_MAX], g[PATH_MAX + 8], cwd[PATH_MAX];
    /* ruta absoluta y real ANTES de crear nada: la parte que ya existe por realpath y el resto tal cual (sin «..») */
    int la;
    if (FPK_ABSOLUTA(dir)) la = snprintf(abs, sizeof abs, "%s", dir);
    else if (getcwd(cwd, sizeof cwd)) la = snprintf(abs, sizeof abs, "%s/%s", cwd, dir);
    else return fprintf(stderr, "fpk: getcwd: %s\n", strerror(errno)), 0;
    if (la < 0 || (size_t)la >= sizeof abs) return fprintf(stderr, "fpk: --extraer %s: ruta demasiado larga\n", dir), 0;
#if defined(_WIN32)
    for (char* q = abs; *q; q++)
        if (*q == '\\') *q = '/';
#endif
    if (strstr(abs, "/../") || (strlen(abs) >= 3 && strcmp(abs + strlen(abs) - 3, "/..") == 0))
        return fprintf(stderr, "fpk: --extraer %s: sin «..», por favor\n", dir), 0;
    snprintf(sube, sizeof sube, "%s", abs);
    const char* resto = "";
    for (;;) {
        if (realpath(sube, real) != NULL) break;
        char* b = strrchr(sube, '/');
        if (b == NULL || b == sube) return fprintf(stderr, "fpk: --extraer %s: ruta imposible\n", dir), 0;
        *b = 0;
        resto = abs + (b - sube);
    }
    if (strlen(real) + strlen(resto) >= sizeof real) return fprintf(stderr, "fpk: --extraer %s: ruta demasiado larga\n", dir), 0;
    strcat(real, resto);
    snprintf(sube, sizeof sube, "%s", real);
    for (;;) {
        struct stat st;
        snprintf(g, sizeof g, "%s/.git", sube);
        if (stat(g, &st) == 0) {
            size_t n = strlen(sube);
            if (strncmp(real + n, "/build/", 7) == 0 || strcmp(real + n, "/build") == 0) break;
            fprintf(stderr, "fpk: %s está dentro del repositorio git %s y fuera de su build/: no extraigo ahí (los datos del juego "
                            "no se versionan)\n", real, sube);
            return 0;
        }
        char* b = strrchr(sube, '/');
        if (b == NULL || b == sube) break;
        *b = 0;
    }
    snprintf(g, sizeof g, "%s/", real);
    if (mkdir_p(g) != 0) return fprintf(stderr, "fpk: no se puede crear %s: %s\n", real, strerror(errno)), 0;
    return 1;
}

/* nombre de una entrada → ruta relativa segura (sin '/' inicial, sin «..» ni componentes vacíos) */
static int nombre_seguro(const char* n) {
    if (n[0] == '/' || n[0] == 0) return 0;
    for (const char* p = n; *p;) {
        const char* q = strchr(p, '/');
        size_t l = q ? (size_t)(q - p) : strlen(p);
        if (l == 0 || (l == 1 && p[0] == '.') || (l == 2 && p[0] == '.' && p[1] == '.')) return 0;
        p += l + (q != NULL);
        if (q && !*p) return 0;
    }
    return 1;
}

/* RKO (13/11/26 22:55) — T7.24b (R): una ruta del FST que el C del juego abre bien y que se puede usar para extraer. FPACK_OpenHead
 * pasa la ruta por strmfe, que corta en el PRIMER punto: con otro punto antes de «.fpk» («dir.x/a.fpk», «../a.fpk») lee la
 * cabecera de OTRO fichero («dir.fpk», «.fpk») y FPACK_Load los datos de este; y con --todos --extraer, «../a.fpk» de un FST
 * fabricado escribía fuera de DIR (y podía caer dentro del repo, fuera de build/). La misma regla que para RUTA.fpk. */
static int ruta_fpk_valida(const char* p) {
    return termina_en_fpk(p) && strchr(p, '.') == p + strlen(p) - 4 && nombre_seguro(p);
}

static int extraer(const Fpk* f, const char* ruta, const char* nombre, const u8* datos, u32 n) {
    char p[PATH_MAX];
    if (f->todos && !ruta_fpk_valida(ruta)) { /* T7.24b (R): defensa doble; volcar ya la ha rechazado */
        fprintf(stderr, "fpk: %s: ruta no segura para extraer\n", ruta);
        return -1;
    }
    if (!nombre_seguro(nombre)) {
        fprintf(stderr, "fpk: %s: nombre de entrada no seguro para extraer: «%s»\n", ruta, nombre);
        return -1;
    }
    if (f->todos) snprintf(p, sizeof p, "%s/%.*s/%s", f->extraer, (int)(strlen(ruta) - 4), ruta, nombre);
    else snprintf(p, sizeof p, "%s/%s", f->extraer, nombre);
    FILE* o = NULL;
    if (mkdir_p(p) != 0 || (o = fopen(p, "wb")) == NULL || (n && fwrite(datos, 1, n, o) != n) || fclose(o) != 0) {
        fprintf(stderr, "fpk: no se puede escribir %s: %s\n", p, strerror(errno));
        return -1;
    }
    return 0;
}

/* Un .fpk: valida la tabla cruda, lo abre con FPACK_OpenHead y carga cada fichero con FPACK_Load. Escribe una línea por fichero. */
static void volcar(Fpk* f, const char* ruta) {
    char motivo[256], rv[1024];
    escapar(rv, sizeof rv, ruta);
    if (!ruta_fpk_valida(ruta)) { /* T7.24b (R): con --todos las rutas vienen del FST, sin la comprobación de RUTA.fpk */
        f->n_fpk++;
        fprintf(stderr, "fpk: %s: ruta que el C del juego no abre bien (un punto antes de «.fpk», «..» o vacía)\n", rv);
        f->n_err++;
        return;
    }
    FpkHeader* crudo = leer_cabecera(ruta, f, motivo, sizeof motivo);
    f->n_fpk++;
    if (!crudo) {
        fprintf(stderr, "fpk: %s: %s\n", ruta, motivo);
        f->n_err++;
        return;
    }
    int count = crudo->count;
    FpkEntry* ce = (FpkEntry*)(crudo + 1);
    volatile int abierto = 0;
    for (volatile int j = 0; j < count; j++) {
        char nombre[sizeof ce[j].name], nv[sizeof ce[j].name * 4 + 1];
        memcpy(nombre, ce[j].name, sizeof nombre);
        escapar(nv, sizeof nv, nombre);
        f->n_fich++;
        if (ce[j].offset == 0) { /* el juego no la ve (FPACK_Search salta offset 0) */
            printf("%s\t%s\t%u\t%u\t-\n", rv, nv, ce[j].csize, ce[j].size);
            fprintf(stderr, "fpk: %s: %s: entrada vacía (offset 0: el juego no la carga)\n", ruta, nv);
            continue;
        }
        int repe = -1;
        for (int k = 0; k < j && repe < 0; k++) /* T7.24b (R): FPACK_Search salta las de offset 0: esas no tapan a esta */
            if (ce[k].offset != 0 && strcmp(ce[k].name, nombre) == 0) repe = k;
        if (repe >= 0) { /* FPACK_Search da siempre la primera: esta no se puede cargar con el C del juego */
            printf("%s\t%s\t%u\t%u\t-\n", rv, nv, ce[j].csize, ce[j].size);
            fprintf(stderr, "fpk: %s: %s: nombre repetido (entrada %d): el juego solo carga la %d\n", ruta, nv, j, repe);
            f->n_err++;
            continue;
        }
        int sig = sigsetjmp(fpk_salto, 1);
        if (sig != 0) { /* el C del juego se ha caído en esta entrada: RAM nueva y se sigue con la siguiente */
            printf("%s\t%s\t%u\t%u\t-\n", rv, nv, ce[j].csize, ce[j].size);
            fprintf(stderr, "fpk: %s: %s: .fpk dañado: el C del juego se cae al cargarlo (señal %d)\n", ruta, nv, sig);
            f->n_err++;
            preparar_ram();
            abierto = 0;
            continue;
        }
        if (!abierto) {
            fpk_armado = 1; /* T7.24b (R) */
            int ab = FPACK_OpenHead((char*)ruta, 1);
            fpk_armado = 0;
            if (ab != 1) {
                fprintf(stderr, "fpk: %s: FPACK_OpenHead no lo abre\n", ruta);
                f->n_err++;
                break;
            }
            FpkHeader* h = DP(FpkHeader, GVP(FpkPack, lbl_8027700C)[0].head);
            if (h->count != count) {
                fprintf(stderr, "fpk: %s: la cabecera del juego dice %d entradas y la cruda %d\n", ruta, h->count, count);
                f->n_err++;
                FPACK_Close(1);
                break;
            }
            abierto = 1;
        }
        u8* buf = gmem_host(FPK_BUF_LO);
        fpk_armado = 1; /* T7.24b (R) */
        u32 n = FPACK_Load(nombre, buf);
        fpk_armado = 0;
        u32 esperado = (ce[j].size + 0x1Fu) & ~0x1Fu;
        if (n != esperado) {
            printf("%s\t%s\t%u\t%u\t-\n", rv, nv, ce[j].csize, ce[j].size);
            fprintf(stderr, "fpk: %s: %s: .fpk dañado: FPACK_Load da %u B y se esperaban %u (LZS que no cuadra)\n", ruta, nv, n,
                    esperado);
            f->n_err++;
            continue;
        }
        if (ce[j].csize == ce[j].size) f->n_sin++;
        printf("%s\t%s\t%u\t%u\t%08X\n", rv, nv, ce[j].csize, ce[j].size, fnv1a(buf, ce[j].size));
        if (f->extraer && extraer(f, rv, nv, buf, ce[j].size) != 0) f->n_err++;
    }
    if (abierto) FPACK_Close(1);
    free((void*)crudo);
}

static int uso(void) {
    fprintf(stderr, "uso: scon4-core fpk ISO                              lista los .fpk del disco (TSV: fpk bytes ficheros)\n"
                    "     scon4-core fpk ISO RUTA.fpk [--extraer DIR]     lista (y extrae) los ficheros de un .fpk\n"
                    "     scon4-core fpk ISO --todos [--extraer DIR]      lo mismo con todos los .fpk del disco\n"
                    "     (TSV: fpk nombre comprimido tamaño fnv1a; «fpk-dump» = «fpk»)\n");
    return 2;
}

int scon4_fpk_main(int argc, char** argv) {
    Fpk f;
    const char *iso = NULL, *ruta = NULL;
    memset(&f, 0, sizeof f);
    for (int i = 1; i < argc; i++) {
        if (strcmp(argv[i], "--todos") == 0) f.todos = 1;
        else if (strcmp(argv[i], "--extraer") == 0 && i + 1 < argc) f.extraer = argv[++i];
        else if (argv[i][0] == '-' && argv[i][1] == '-') return uso();
        else if (!iso) iso = argv[i];
        else if (!ruta) ruta = argv[i];
        else return uso();
    }
    if (!iso || (ruta && f.todos) || (f.extraer && !ruta && !f.todos)) return uso();
    if (access(iso, R_OK) != 0) {
        fprintf(stderr, "fpk: no se puede leer la ISO %s: %s\n", iso, strerror(errno));
        return 1;
    }
    if (ruta) {
        while (*ruta == '/') ruta++;
        if (!termina_en_fpk(ruta) || strchr(ruta, '.') != ruta + strlen(ruta) - 4) {
            fprintf(stderr, "fpk: %s: no es una ruta .fpk (FPACK_OpenHead cambia la extensión a partir del primer punto)\n", ruta);
            return 1;
        }
    }
    if (f.extraer && !destino_valido(f.extraer)) return 1;

    BootState bs;
    if (gmem_init() != 0) return 1;
    if (boot_from_iso(iso, &bs) != 0 || gos_dvd_mount(iso) != 0) return 1;
    if (bs.dol.variant == DOL_UNKNOWN) {
        fprintf(stderr, "fpk: %s no es G4NJDA ni SG4JDA (el C del juego necesita las variables de su DOL)\n", iso);
        return 1;
    }
    u32 techo = (bs.fst_addr < bs.bi2_addr ? bs.fst_addr : bs.bi2_addr) & ~0xFFFu;
    u32 guarda = techo - 0x1000u; /* página de guarda: lo que se salga del búfer cae aquí */
    if (bs.dol.bss_addr + bs.dol.bss_size > FPK_HEAP_LO || techo <= FPK_BUF_LO) {
        fprintf(stderr, "fpk: el DOL o el FST pisan el mapa de RAM de esta orden\n");
        return 1;
    }
    f.buf_cap = guarda - FPK_BUF_LO;
    if (mprotect(gmem_host(guarda), 0x1000, PROT_NONE) != 0) {
        fprintf(stderr, "fpk: no se puede poner la página de guarda: %s\n", strerror(errno));
        return 1;
    }
    preparar_ram();
    struct sigaction sa, viejas[3];
    memset(&sa, 0, sizeof sa);
    sa.sa_handler = fpk_caida;
    sa.sa_flags = SA_NODEFER;
    int sigs[3] = {SIGSEGV, SIGBUS, SIGABRT};
    for (int i = 0; i < 3; i++) sigaction(sigs[i], &sa, &viejas[i]);

    int rc = 0;
    if (ruta && DVDConvertPathToEntrynum((char*)ruta) < 0) {
        fprintf(stderr, "fpk: %s: no está en el disco\n", ruta);
        rc = 1;
    } else if (ruta || f.todos) {
        printf("# fpk\tnombre\tcomprimido\ttamaño\tfnv1a\n");
        if (ruta) volcar(&f, ruta);
        for (u32 i = 1; f.todos && i < gos_dvd_entradas(); i++) {
            const char* p = gos_dvd_entrada(i, NULL);
            if (p && termina_en_fpk(p)) volcar(&f, p);
        }
        fprintf(stderr, "fpk: %d .fpk, %d ficheros (%d sin comprimir), %d errores\n", f.n_fpk, f.n_fich, f.n_sin, f.n_err);
        rc = f.n_err != 0 || f.n_fpk == 0;
    } else { /* lista de los .fpk del disco */
        printf("# fpk\tbytes\tficheros\n");
        for (u32 i = 1; i < gos_dvd_entradas(); i++) {
            u32 largo = 0;
            const char* p = gos_dvd_entrada(i, &largo);
            if (!p || !termina_en_fpk(p)) continue;
            char motivo[256], pv[1024];
            FpkHeader* t = leer_cabecera(p, &f, motivo, sizeof motivo);
            f.n_fpk++;
            if (t) {
                escapar(pv, sizeof pv, p);
                printf("%s\t%u\t%d\n", pv, largo, t->count);
                f.n_fich += t->count;
                free((void*)t);
            } else {
                escapar(pv, sizeof pv, p);
                printf("%s\t%u\t-\n", pv, largo);
                fprintf(stderr, "fpk: %s: %s\n", p, motivo);
                f.n_err++;
            }
        }
        fprintf(stderr, "fpk: %d .fpk, %d ficheros, %d errores\n", f.n_fpk, f.n_fich, f.n_err);
        rc = f.n_err != 0;
    }
    fflush(stdout);
    for (int i = 0; i < 3; i++) sigaction(sigs[i], &viejas[i], NULL);
    mprotect(gmem_host(guarda), 0x1000, PROT_READ | PROT_WRITE);
    gos_dvd_unmount();
    gmem_shutdown();
    return rc;
}
