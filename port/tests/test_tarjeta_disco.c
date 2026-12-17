/* RKO (17/11/26 14:45) — T8.7 (A): las partidas en el disco (os/tarjeta.h, bloque «T8.7»). Escribe solo en la carpeta que se le da (dentro
 * de la build); nunca toca ~/.local, ~/.config ni las partidas del usuario (XDG_DATA_HOME y HOME apuntan a esa carpeta).
 *   1. Formato sin ISO: el nombre de Dolphin con su escape; listar, el .gci de un fichero, añadir (como __CARDAllocBlock, en la copia que no
 *      es la vigente) y quitar sobre la ref; EXIST, NOENT e INSSPACE; la escritura atómica y sus fallos simulados (abrir, escribir, rename):
 *      el fichero de antes sigue entero y no queda el temporal.
 *   2. La regla de encendido: sin la variable y sin ventana visible, NO; visible → gci: de $XDG_DATA_HOME/scon4/tarjeta/A (creada); XDG
 *      relativo o vacío → $HOME/.local/share/…; SCON4_TARJETA=no la apaga también al jugar. La clave: ref = carpeta vacía; «ninguna».
 *   3. Con la ISO (el CARD del SDK sobre la tarjeta, en tiempo virtual, como test_card): con gci: crear, escribir y SetStatus llegan al
 *      .gci (igual byte a byte a tarjeta_gci_de de la imagen); un rename que falla deja el .gci de antes y se reintenta en la operación
 *      siguiente; gos_tarjeta_volcar (lo del atexit) vuelca lo pendiente; otra ejecución con la misma carpeta lee la partida; borrar →
 *      «.gci.deleted». Con raw: la .raw del disco = la imagen; un .raw de solo lectura no se toca. Y la simulación no ve el host: la misma
 *      secuencia con ref, con gci: y con fallos de E/S da las mismas horas virtuales de cada callback, la misma imagen y la misma área de
 *      trabajo. */
#include <errno.h>
#include <limits.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <dirent.h>
#include <sys/stat.h>
#include <unistd.h>

#include "boot.h"
#include "game/sdk.h"
#include "guestmem.h"
#include "os/card.h"
#include "os/gos.h"
#include "os/tarjeta.h"

static int fails;
#define CHECK(c)                                                                         \
    do {                                                                                 \
        if (!(c)) fprintf(stderr, "FALLO %s:%d: %s\n", __FILE__, __LINE__, #c), fails++; \
    } while (0)
#define CHECKEQ(a, b)                                                                                                     \
    do {                                                                                                                  \
        long long _a = (long long)(a), _b = (long long)(b);                                                               \
        if (_a != _b) fprintf(stderr, "FALLO %s:%d: %s = %lld, esperado %lld\n", __FILE__, __LINE__, #a, _a, _b), fails++; \
    } while (0)

#define SECTOR 0x2000u
static char base[4096];

static char* ruta(const char* rel) {
    static char r[4][1100];
    static int k;
    k = (k + 1) & 3;
    snprintf(r[k], sizeof r[k], "%s/%s", base, rel);
    return r[k];
}

static u8* leer(const char* p, u32* len) {
    FILE* f = fopen(p, "rb");
    long n;
    u8* b;
    if (!f) return NULL;
    fseek(f, 0, SEEK_END), n = ftell(f), fseek(f, 0, SEEK_SET);
    b = malloc((size_t)n + 1);
    if (fread(b, 1, (size_t)n, f) != (size_t)n) n = -1;
    fclose(f);
    *len = (u32)n;
    return b;
}

static int existe(const char* p) { return access(p, F_OK) == 0; }

/* deja la carpeta sin .gci (los de una pasada anterior pasan a .gci.deleted, como hace el port: nada se borra) */
static void apartar(const char* carpeta) {
    DIR* d = opendir(carpeta);
    struct dirent* e;
    char a[1200], b[1300];
    if (!d) return;
    while ((e = readdir(d)) != NULL) {
        size_t l = strlen(e->d_name);
        if (l > 4 && strcmp(e->d_name + l - 4, ".gci") == 0) {
            snprintf(a, sizeof a, "%s/%s", carpeta, e->d_name);
            snprintf(b, sizeof b, "%s.deleted", a);
            rename(a, b);
        }
    }
    closedir(d);
}

static int n_tmp(const char* carpeta) {
    DIR* d = opendir(carpeta);
    struct dirent* e;
    int n = 0;
    if (!d) return 0;
    while ((e = readdir(d)) != NULL) {
        size_t l = strlen(e->d_name);
        if (l > 4 && strcmp(e->d_name + l - 4, ".tmp") == 0) n++;
    }
    closedir(d);
    return n;
}

/* un .gci sintético: juego, compañía, nombre y nb bloques con un patrón */
static u8* gci_sintetico(const char* juego, const char* comp, const char* nombre, u16 nb, u8 semilla, u32* len) {
    u8* g = calloc(1, TARJETA_DENTRY + (size_t)nb * SECTOR);
    u32 i;
    memset(g, 0xFF, TARJETA_DENTRY);
    memcpy(g, juego, 4), memcpy(g + 4, comp, 2), g[6] = 0xFF, g[7] = 0;
    memset(g + 8, 0, 32), memcpy(g + 8, nombre, strlen(nombre));
    g[0x28] = g[0x29] = g[0x2A] = 0, g[0x2B] = 0x10;
    g[0x34] = 4, g[0x35] = 0;
    g[0x36] = g[0x37] = 0xFF;
    g[0x38] = (u8)(nb >> 8), g[0x39] = (u8)nb;
    for (i = 0; i < (u32)nb * SECTOR; i++) g[TARJETA_DENTRY + i] = (u8)(i * 13 + semilla + (i >> 9));
    *len = TARJETA_DENTRY + (u32)nb * SECTOR;
    return g;
}

/* ------------------------------------------------------------------------------------------------- 1. formato ---- */
static void prueba_formato(void) {
    char nom[256], err[200];
    u8 d[TARJETA_DENTRY];
    u32 len, gl, gl2;
    u8 *img, *g, *g2, *g3, *gr;
    TarjetaFichero fs[TARJETA_MAX_FICHEROS];
    int n, i;

    memset(d, 0, sizeof d);
    memcpy(d, "G4NJDA", 6), memcpy(d + 8, "NARUTO4_DATA_sys", 16);
    tarjeta_nombre_gci(d, nom, sizeof nom);
    CHECK(strcmp(nom, "DA-G4NJ-NARUTO4_DATA_sys.gci") == 0);
    memcpy(d, "SG4JDA", 6), memcpy(d + 8, "SNARUTO4_DATA_sys", 17);
    tarjeta_nombre_gci(d, nom, sizeof nom);
    CHECK(strcmp(nom, "DA-SG4J-SNARUTO4_DATA_sys.gci") == 0);
    memset(d + 8, 0, 32), memcpy(d + 8, "a__b:c/\x82\x01", 9);
    tarjeta_nombre_gci(d, nom, sizeof nom);
    CHECK(strcmp(nom, "DA-SG4J-a__5f____5f__b__3a__c__2f____82____01__.gci") == 0);
    memset(d + 8, 'x', 32); /* sin nulo: 32 caracteres */
    tarjeta_nombre_gci(d, nom, sizeof nom);
    CHECKEQ(strlen(nom), 8 + 32 + 4);
    tarjeta_nombre_gci(d, nom, 10); /* corto: nunca se pasa */
    CHECK(strlen(nom) < 10);

    img = tarjeta_formatear(2043, 1, TARJETA_REF_FLASHID, TARJETA_REF_HORA, &len);
    CHECK(img != NULL);
    CHECKEQ(tarjeta_listar(img, len, fs, err, sizeof err), 0);
    g = gci_sintetico("G4NJ", "DA", "NARUTO4_DATA_sys", 2, 1, &gl);
    g2 = gci_sintetico("G3NJ", "DA", "OTRO", 3, 2, &gl2);
    CHECKEQ(tarjeta_anadir_gci(img, len, g, gl, err, sizeof err), 0);
    CHECKEQ(tarjeta_anadir_gci(img, len, g, gl, err, sizeof err), -1); /* EXIST */
    CHECK(strstr(err, "EXIST") != NULL);
    CHECKEQ(tarjeta_anadir_gci(img, len, g, gl - 1, err, sizeof err), -1);
    CHECKEQ(tarjeta_anadir_gci(img, len, g2, gl2, err, sizeof err), 0);
    n = tarjeta_listar(img, len, fs, err, sizeof err);
    CHECKEQ(n, 2);
    if (n == 2) {
        CHECKEQ(fs[0].primero, 5);
        CHECKEQ(fs[0].bloques, 2);
        CHECKEQ(fs[1].primero, 7);
        CHECKEQ(fs[1].bloques, 3);
        g3 = tarjeta_gci_de(img, len, &fs[1], &gl);
        CHECK(g3 && gl == gl2 && memcmp(g3 + TARJETA_DENTRY, g2 + TARJETA_DENTRY, gl2 - TARJETA_DENTRY) == 0);
        CHECK(g3 && memcmp(g3, g2, 0x36) == 0 && g3[0x36] == 0 && g3[0x37] == 7);
        free(g3);
    }
    /* añadir escribe en la copia que no es la vigente, con checkCode + 1 (__CARDUpdateDir sobre la copia de trabajo que VerifyDir deja en el
     * hueco de la más vieja): la ref sale con 0 y 1; la 1.ª alta va al 0 con 2, la 2.ª al 1 con 3 */
    CHECKEQ(((img[SECTOR + 0x1FFA] << 8) | img[SECTOR + 0x1FFB]), 2);
    CHECKEQ(((img[2 * SECTOR + 0x1FFA] << 8) | img[2 * SECTOR + 0x1FFB]), 3);
    CHECKEQ(((img[3 * SECTOR + 4] << 8) | img[3 * SECTOR + 5]), 2);
    CHECKEQ(((img[4 * SECTOR + 4] << 8) | img[4 * SECTOR + 5]), 3);
    /* quitar el primero: libres vuelven; el siguiente que entra usa los bloques de detrás de lastSlot y da la vuelta */
    CHECKEQ(tarjeta_quitar(img, len, fs[0].slot, err, sizeof err), 0);
    CHECKEQ(tarjeta_quitar(img, len, fs[0].slot, err, sizeof err), -1);
    n = tarjeta_listar(img, len, fs, err, sizeof err);
    CHECKEQ(n, 1);
    /* una imagen con la FAT rota en las dos copias: listar falla */
    {
        u8* rota = malloc(len);
        memcpy(rota, img, len);
        rota[3 * SECTOR + 100] ^= 1, rota[4 * SECTOR + 100] ^= 1;
        CHECKEQ(tarjeta_listar(rota, len, fs, err, sizeof err), -1);
        free(rota);
    }
    /* llena: 2043 - 3 libres; uno de 2041 entra, otro de 1 no */
    {
        u32 lg;
        u8* grande = gci_sintetico("ZZZZ", "01", "GRANDE", 2040, 3, &lg);
        CHECKEQ(tarjeta_anadir_gci(img, len, grande, lg, err, sizeof err), 0);
        free(grande);
        grande = gci_sintetico("ZZZZ", "01", "UNO", 1, 3, &lg);
        CHECKEQ(tarjeta_anadir_gci(img, len, grande, lg, err, sizeof err), -1);
        CHECK(strstr(err, "INSSPACE") != NULL);
        free(grande);
    }
    free(img);
    /* NOENT: 127 ficheros de un bloque */
    img = tarjeta_formatear(251, 1, TARJETA_REF_FLASHID, TARJETA_REF_HORA, &len);
    for (i = 0; i < 128; i++) {
        char nm[16];
        u32 lg;
        snprintf(nm, sizeof nm, "F%03d", i);
        gr = gci_sintetico("ZZZZ", "01", nm, 1, (u8)i, &lg);
        if (i < 127) CHECKEQ(tarjeta_anadir_gci(img, len, gr, lg, err, sizeof err), 0);
        else CHECK(tarjeta_anadir_gci(img, len, gr, lg, err, sizeof err) == -1 && strstr(err, "NOENT"));
        free(gr);
    }
    CHECKEQ(tarjeta_listar(img, len, fs, err, sizeof err), 127);
    free(img);

    /* escritura atómica y sus fallos */
    {
        const char* p = ruta("atomico.bin");
        u32 l;
        u8* b;
        static const char A[] = "contenido A", B[] = "contenido B, más largo";
        int etapa;
        CHECKEQ(tarjeta_escribir_atomico(p, A, sizeof A), 0);
        for (etapa = 1; etapa <= 3; etapa++) {
            gos_tarjeta_fallar_es(etapa, 1);
            errno = 0;
            CHECKEQ(tarjeta_escribir_atomico(p, B, sizeof B), -1);
            CHECKEQ(errno, EIO);
            b = leer(p, &l);
            CHECK(b && l == sizeof A && memcmp(b, A, l) == 0); /* el de antes, entero */
            free(b);
            CHECKEQ(n_tmp(base), 0);
        }
        CHECKEQ(tarjeta_escribir_atomico(p, B, sizeof B), 0);
        b = leer(p, &l);
        CHECK(b && l == sizeof B && memcmp(b, B, l) == 0);
        free(b);
        CHECKEQ(tarjeta_escribir_atomico(ruta("no_existe/x.bin"), A, sizeof A), -1);
    }
    free(g), free(g2);
}

/* ------------------------------------------------------------------------------------- 2. regla de encendido ---- */
static void prueba_regla(void) {
    char c[1200], esperado[1200];
    char clave_ref[40];
    struct stat st;

    unsetenv("SCON4_TARJETA");
#if defined(_WIN32)
    /* RKO (11/12/26 19:20) — T10.2 (F10): en Windows la carpeta por defecto es %APPDATA%\scon4\tarjeta\A (tarjeta.c); lo mismo con APPDATA */
    setenv("APPDATA", ruta("xdg_sin_ventana"), 1);
#else
    setenv("XDG_DATA_HOME", ruta("xdg_sin_ventana"), 1);
    setenv("HOME", ruta("home"), 1);
#endif
    CHECKEQ(gos_tarjeta_arranque(0), 0);
    CHECKEQ(gos_tarjeta(), TARJETA_NO);
    CHECK(strcmp(gos_tarjeta_clave(), "no") == 0);
    CHECK(stat(ruta("xdg_sin_ventana"), &st) != 0); /* sin ventana visible no se crea nada */
#if defined(_WIN32)
    setenv("APPDATA", ruta("xdg"), 1);
    CHECKEQ(tarjeta_carpeta_defecto(c, sizeof c), 0);
    snprintf(esperado, sizeof esperado, "%s\\scon4\\tarjeta\\A", ruta("xdg"));
#else
    setenv("XDG_DATA_HOME", ruta("xdg"), 1);
    CHECKEQ(tarjeta_carpeta_defecto(c, sizeof c), 0);
    snprintf(esperado, sizeof esperado, "%s/scon4/tarjeta/A", ruta("xdg"));
#endif
    CHECK(strcmp(c, esperado) == 0);
    apartar(esperado);
    CHECKEQ(gos_tarjeta_arranque(1), 0);
    CHECKEQ(gos_tarjeta(), TARJETA_GCI);
    CHECK(stat(esperado, &st) == 0 && S_ISDIR(st.st_mode));
    CHECKEQ(gos_tarjeta_persiste(), 1);
    CHECK(gos_tarjeta_descripcion() && strstr(gos_tarjeta_descripcion(), esperado));
    snprintf(clave_ref, sizeof clave_ref, "%s", gos_tarjeta_clave());
    CHECK(strncmp(clave_ref, "fnv=", 4) == 0);
    /* la carpeta vacía y la ref: el juego ve lo mismo, misma clave */
    CHECKEQ(gos_tarjeta_fijar(TARJETA_REF, NULL), 0);
    CHECK(strcmp(gos_tarjeta_clave(), clave_ref) == 0);
    CHECKEQ(gos_tarjeta_persiste(), 0);
    CHECKEQ(gos_tarjeta_fijar(TARJETA_NINGUNA, NULL), 0);
    CHECK(strcmp(gos_tarjeta_clave(), "ninguna") == 0);
    /* SCON4_TARJETA=no la apaga al jugar; ref manda sobre la ventana */
    setenv("SCON4_TARJETA", "no", 1);
    CHECKEQ(gos_tarjeta_arranque(1), 0);
    CHECKEQ(gos_tarjeta(), TARJETA_NO);
    setenv("SCON4_TARJETA", "ref", 1);
    CHECKEQ(gos_tarjeta_arranque(1), 0);
    CHECKEQ(gos_tarjeta(), TARJETA_REF);
    CHECKEQ(gos_tarjeta_persiste(), 0);
    setenv("SCON4_TARJETA", "", 1); /* vacía = sin definir */
    CHECKEQ(gos_tarjeta_arranque(0), 0);
    CHECKEQ(gos_tarjeta(), TARJETA_NO);
    unsetenv("SCON4_TARJETA");
#if defined(_WIN32)
    /* sin APPDATA no hay carpeta por defecto (en Windows no hay HOME de reserva) */
    unsetenv("APPDATA");
    CHECKEQ(tarjeta_carpeta_defecto(c, sizeof c), -1);
    setenv("APPDATA", ruta("xdg"), 1);
#else
    /* XDG relativo → HOME */
    setenv("XDG_DATA_HOME", "relativa/no/vale", 1);
    CHECKEQ(tarjeta_carpeta_defecto(c, sizeof c), 0);
    snprintf(esperado, sizeof esperado, "%s/.local/share/scon4/tarjeta/A", ruta("home"));
    CHECK(strcmp(c, esperado) == 0);
    unsetenv("XDG_DATA_HOME");
    apartar(esperado);
    CHECKEQ(gos_tarjeta_arranque(1), 0);
    CHECKEQ(gos_tarjeta(), TARJETA_GCI);
    CHECK(stat(esperado, &st) == 0 && S_ISDIR(st.st_mode));
#endif
    CHECKEQ(tarjeta_carpeta_defecto(c, 8), -1); /* no cabe */
#if defined(_WIN32)
    unsetenv("APPDATA"); /* T10.2: en Windows, APPDATA hace de HOME */
#else
    unsetenv("HOME");
#endif
    CHECKEQ(tarjeta_carpeta_defecto(c, sizeof c), -1);
    CHECKEQ(gos_tarjeta_arranque(1), 0); /* sin HOME: apagada, con un aviso */
    CHECKEQ(gos_tarjeta(), TARJETA_NO);
#if defined(_WIN32)
    setenv("APPDATA", ruta("xdg"), 1); /* la carpeta por defecto vuelve a ser «esperado» (en Linux, la de HOME) */
#else
    setenv("HOME", ruta("home"), 1);
#endif
    /* RKO (17/11/26 15:19) — T8.7 (R): en la carpeta por defecto, un .gci que no se puede cargar (corto, repetido) se salta con un aviso y se queda
     * sin tocar; la imagen = la de la carpeta con solo el bueno. Con gci: de SCON4_TARJETA, lo de siempre (2). */
    {
        static u8 g[0x40 + SECTOR];
        char solo[1100], mala[1100];
        u32 l;
        u8* r;
        snprintf(solo, sizeof solo, "%s", ruta("solo_bueno"));
        mkdir(solo, 0777);
        apartar(solo);
        apartar(esperado);
        memset(g, 0, sizeof g);
        memcpy(g, "GTST01", 6), memcpy(g + 8, "uno", 3), g[0x38] = 0, g[0x39] = 1;
        CHECKEQ(tarjeta_escribir_atomico(ruta("solo_bueno/01-GTST-uno.gci"), g, sizeof g), 0);
        snprintf(mala, sizeof mala, "%s/01-GTST-uno.gci", esperado);
        CHECKEQ(tarjeta_escribir_atomico(mala, g, sizeof g), 0);
        snprintf(mala, sizeof mala, "%s/b_repetido.gci", esperado);
        CHECKEQ(tarjeta_escribir_atomico(mala, g, sizeof g), 0);
        snprintf(mala, sizeof mala, "%s/c_corto.gci", esperado);
        CHECKEQ(tarjeta_escribir_atomico(mala, g, 100), 0);
        CHECKEQ(gos_tarjeta_fijar(TARJETA_GCI, solo), 0);
        snprintf(clave_ref, sizeof clave_ref, "%s", gos_tarjeta_clave());
        CHECKEQ(gos_tarjeta_arranque(1), 0);
        CHECKEQ(gos_tarjeta(), TARJETA_GCI);
        CHECK(strcmp(gos_tarjeta_clave(), clave_ref) == 0);
        r = leer(mala, &l);
        CHECK(r && l == 100);
        free(r);
        snprintf(c, sizeof c, "gci:%s", esperado);
        setenv("SCON4_TARJETA", c, 1);
        CHECKEQ(gos_tarjeta_arranque(1), 2);
        unsetenv("SCON4_TARJETA");
        apartar(esperado);
    }
    CHECKEQ(gos_tarjeta_fijar(TARJETA_NO, NULL), 0);
}

/* --------------------------------------------------------------------------------- 3. con la ISO y el SDK ---- */
#define DTHREAD  0x80900000u
#define WORKAREA 0x80B00000u
#define FINFO    0x80A00000u
#define STAT     0x80A00100u
#define BUF      0x80C00000u
#define BUF2     0x80C10000u
#define MAXEV 512

typedef struct Pasada {
    OSTime t[MAXEV];
    s32 r[MAXEV];
    int n;
    u8* img;
    u32 len;
    u8 wa[CARD_WORKAREA_SIZE];
} Pasada;
static Pasada pas[3];
static Pasada* pa;
static int caso; /* 0 ref, 1 gci: con comprobaciones del disco y fallos, 2 gci: otra vez (lee lo de 1) */
static char nom_gci[1200];

static void cb_api(s32 chan, s32 result) {
    (void)chan;
    if (pa && pa->n < MAXEV) pa->t[pa->n] = OSGetTime(), pa->r[pa->n] = result, pa->n++;
}
static void cb_det(s32 chan, s32 result) { (void)chan, (void)result; }
static s32 esperar(s32 chan) {
    int v = 0;
    while (CARDGetResultCode(chan) == CARD_RESULT_BUSY && v < 2000000) gos_advance(2000), v++;
    return CARDGetResultCode(chan);
}
static CARDFileInfo* fi(u32 a) { return DP(CARDFileInfo, a); }
static u8* mem(u32 a) { return DP(u8, a); }

/* el .gci del disco es el fichero 0 de la imagen, byte a byte */
static void gci_igual_imagen(void) {
    u32 len, gl, dl;
    u8* img = gos_tarjeta_imagen(0, &len);
    TarjetaFichero fs[TARJETA_MAX_FICHEROS];
    char err[100];
    u8 *g = NULL, *dsk;
    if (tarjeta_listar(img, len, fs, err, sizeof err) >= 1) g = tarjeta_gci_de(img, len, &fs[0], &gl);
    dsk = leer(nom_gci, &dl);
    CHECK(g && dsk && dl == gl && memcmp(g, dsk, gl) == 0);
    free(g), free(dsk);
}

static void secuencia(void) {
    CARDStat* st = DP(CARDStat, STAT);
    u32 dl, i;
    u8* dsk;

    CARDInit();
    CHECKEQ(CARDMountAsync(0, mem(WORKAREA), cb_det, cb_api), CARD_RESULT_READY);
    CHECKEQ(esperar(0), CARD_RESULT_READY);
    if (caso == 2) { /* otra ejecución: la partida que dejó la anterior */
        CHECKEQ(CARDOpen(0, "SCON4_PRUEBA_sys", fi(FINFO)), CARD_RESULT_READY);
        memset(mem(BUF2), 0, 2 * SECTOR);
        CHECKEQ(CARDReadAsync(fi(FINFO), mem(BUF2), 2 * SECTOR, 0, cb_api), CARD_RESULT_READY);
        CHECKEQ(esperar(0), CARD_RESULT_READY);
        for (i = 0; i < 2 * SECTOR; i++) mem(BUF)[i] = (u8)(i * 5 + 3);
        CHECK(memcmp(mem(BUF), mem(BUF2), 2 * SECTOR) == 0);
        CHECKEQ(CARDClose(fi(FINFO)), CARD_RESULT_READY);
        /* borrar → .gci.deleted */
        CHECKEQ(CARDDeleteAsync(0, "SCON4_PRUEBA_sys", cb_api), CARD_RESULT_READY);
        CHECKEQ(esperar(0), CARD_RESULT_READY);
        CHECK(!existe(nom_gci));
        {
            char del[1300];
            snprintf(del, sizeof del, "%s.deleted", nom_gci);
            dsk = leer(del, &dl);
            CHECK(dsk && dl == TARJETA_DENTRY + 2 * SECTOR);
            free(dsk);
        }
        CHECKEQ(CARDUnmount(0), CARD_RESULT_READY);
        return;
    }
    /* crear: el .gci aparece con el nombre de Dolphin (juego y compañía del disco) */
    CHECKEQ(CARDCreateAsync(0, "SCON4_PRUEBA_sys", 2 * SECTOR, fi(FINFO), cb_api), CARD_RESULT_READY);
    CHECKEQ(esperar(0), CARD_RESULT_READY);
    if (caso == 1) {
        CHECK(existe(nom_gci));
        gci_igual_imagen();
    }
    /* escribir */
    for (i = 0; i < 2 * SECTOR; i++) mem(BUF)[i] = (u8)(i * 7 + (i >> 8));
    CHECKEQ(CARDWriteAsync(fi(FINFO), mem(BUF), 2 * SECTOR, 0, cb_api), CARD_RESULT_READY);
    CHECKEQ(esperar(0), CARD_RESULT_READY);
    if (caso == 1) {
        gci_igual_imagen();
        dsk = leer(nom_gci, &dl);
        CHECK(dsk && memcmp(dsk + TARJETA_DENTRY, mem(BUF), 2 * SECTOR) == 0);
        free(dsk);
    }
    /* escribir otra vez con el rename fallando (en todos los avisos de fin: el SDK da dos al acabar de escribir el directorio, el de
     * __CARDWrite y el de __CARDUpdateDir): el .gci de antes sigue entero; la simulación no se entera */
    for (i = 0; i < 2 * SECTOR; i++) mem(BUF)[i] = (u8)(i * 5 + 3);
    if (caso == 1) gos_tarjeta_fallar_es(3, 1000);
    CHECKEQ(CARDWriteAsync(fi(FINFO), mem(BUF), 2 * SECTOR, 0, cb_api), CARD_RESULT_READY);
    CHECKEQ(esperar(0), CARD_RESULT_READY);
    if (caso == 1) {
        dsk = leer(nom_gci, &dl);
        CHECK(dsk && dl == TARJETA_DENTRY + 2 * SECTOR && memcmp(dsk + TARJETA_DENTRY, mem(BUF), 2 * SECTOR) != 0);
        free(dsk);
        CHECKEQ(n_tmp(ruta("gci")), 0);
        gos_tarjeta_fallar_es(0, 0);
    }
    /* la operación siguiente (CARDGetStatus, síncrona: también acaba con __CARDPutControlBlock) reintenta y ahora sí */
    CHECKEQ(CARDGetStatus(0, 0, st), CARD_RESULT_READY);
    if (caso == 1) {
        gci_igual_imagen();
        dsk = leer(nom_gci, &dl);
        CHECK(dsk && memcmp(dsk + TARJETA_DENTRY, mem(BUF), 2 * SECTOR) == 0 && dsk[0x07] != CARD_STAT_BANNER_C8);
        free(dsk);
    }
    /* SetStatus con la escritura del temporal fallando: el .gci se queda con la entrada de antes hasta gos_tarjeta_volcar (el atexit) */
    st->bannerFormat = CARD_STAT_BANNER_C8;
    st->iconAddr = 0;
    st->iconFormat = CARD_STAT_ICON_C8;
    st->iconSpeed = CARD_STAT_SPEED_SLOW;
    st->commentAddr = 0x1C0 - 0x40;
    if (caso == 1) gos_tarjeta_fallar_es(2, 1000);
    CHECKEQ(CARDSetStatusAsync(0, 0, st, cb_api), CARD_RESULT_READY);
    CHECKEQ(esperar(0), CARD_RESULT_READY);
    if (caso == 1) {
        dsk = leer(nom_gci, &dl);
        CHECK(dsk && dsk[0x07] != CARD_STAT_BANNER_C8);
        free(dsk);
        CHECKEQ(n_tmp(ruta("gci")), 0);
        gos_tarjeta_fallar_es(0, 0);
        gos_tarjeta_volcar(); /* lo que hace el atexit (exit(4), exit(5)) */
        gci_igual_imagen();
        dsk = leer(nom_gci, &dl);
        CHECK(dsk && dsk[0x07] == CARD_STAT_BANNER_C8);
        free(dsk);
    }
    CHECKEQ(CARDClose(fi(FINFO)), CARD_RESULT_READY);
    CHECKEQ(CARDUnmount(0), CARD_RESULT_READY);
}

static void arrancar(int m, const char* arg) {
    memset(gmem_host(DTHREAD), 0, 0x400);
    memset(gmem_host(0x80A00000u), 0, 0x300000);
    memset(gmem_host(CARD_BLOCK_ADDR), 0, 0x240);
    memset(gmem_host(CARD_ENCODE_ADDR), 0, 4);
    ((gu32*)gmem_host(0x800000F8u))->v = 162000000u;
    CHECKEQ(gos_tarjeta_fijar(m, arg), 0);
    gos_init(DTHREAD);
}

static void pasada(int k, int m, const char* arg) {
    u32 len;
    u8* img;

    caso = k;
    pa = &pas[k];
    memset(pa, 0, sizeof *pa);
    arrancar(m, arg);
    gos_run_main(secuencia);
    img = gos_tarjeta_imagen(0, &len);
    if (img) {
        pa->img = malloc(len);
        memcpy(pa->img, img, len);
        pa->len = len;
    }
    memcpy(pa->wa, gmem_host(WORKAREA), CARD_WORKAREA_SIZE);
    pa = NULL;
}

static void prueba_sdk(void) {
    char* gci = ruta("gci");
    char* raw = ruta("tarjeta.raw");
    u32 len, dl;
    u8 *img, *dsk;
    char nom[256];
    u8 d[TARJETA_DENTRY];

    mkdir(gci, 0777);
    apartar(gci);
    memset(d, 0, sizeof d);
    memcpy(d, mem(0x80000000u), 4), memcpy(d + 4, mem(0x80000004u), 2), memcpy(d + 8, "SCON4_PRUEBA_sys", 16);
    tarjeta_nombre_gci(d, nom, sizeof nom);
    CHECK(strcmp(nom, "DA-G4NJ-SCON4_PRUEBA_sys.gci") == 0);
    snprintf(nom_gci, sizeof nom_gci, "%s/%s", gci, nom);

    pasada(0, TARJETA_REF, NULL);
    pasada(1, TARJETA_GCI, gci);
    /* la simulación no ve el host: ref y gci: (con fallos de E/S) igual */
    CHECK(pas[0].n >= 5 && pas[0].n == pas[1].n);
    CHECK(memcmp(pas[0].t, pas[1].t, sizeof pas[0].t) == 0 && memcmp(pas[0].r, pas[1].r, sizeof pas[0].r) == 0);
    CHECK(pas[0].img && pas[1].img && pas[0].len == pas[1].len && memcmp(pas[0].img, pas[1].img, pas[0].len) == 0);
    CHECK(memcmp(pas[0].wa, pas[1].wa, CARD_WORKAREA_SIZE) == 0);
    /* otra ejecución con la misma carpeta: lee la partida y la borra */
    pasada(2, TARJETA_GCI, gci);
    CHECK(pas[2].n >= 2);

    /* raw: la .raw del disco = la imagen; de solo lectura no se toca */
    img = tarjeta_formatear(2043, 1, TARJETA_REF_FLASHID, TARJETA_REF_HORA, &len);
    chmod(raw, 0644);
    CHECKEQ(tarjeta_escribir_atomico(raw, img, len), 0);
    pasada(0, TARJETA_RAW, raw);
    dsk = leer(raw, &dl);
    CHECK(pas[0].img && dsk && dl == pas[0].len && memcmp(dsk, pas[0].img, dl) == 0 && memcmp(dsk, img, dl) != 0);
    free(dsk);
    CHECKEQ(tarjeta_escribir_atomico(raw, img, len), 0);
    chmod(raw, 0444);
    pasada(0, TARJETA_RAW, raw);
    CHECKEQ(gos_tarjeta_persiste(), 0);
    dsk = leer(raw, &dl);
    CHECK(dsk && dl == len && memcmp(dsk, img, len) == 0); /* sin tocar */
    CHECK(pas[0].img && memcmp(pas[0].img, img, len) != 0); /* aunque en memoria sí ha cambiado */
    free(dsk);
    chmod(raw, 0644);
    free(img);
    CHECKEQ(gos_tarjeta_fijar(TARJETA_NO, NULL), 0);
}

int main(int argc, char** argv) {
    BootState bs;

    if (argc < 3) {
        fprintf(stderr, "uso: test_tarjeta_disco CARPETA ISO\n");
        return 2;
    }
    mkdir(argv[1], 0777);
    if (realpath(argv[1], base) == NULL) return 2; /* XDG_DATA_HOME tiene que ser absoluta */
    prueba_formato();
    prueba_regla();
    if (fails) goto fin;
    setenv("SCON4_UNIMPL", "tolerant", 1);
    if (gmem_init() != 0) return 1;
    if (boot_from_iso(argv[2], &bs) != 0) {
        printf("test_tarjeta_disco: formato y regla OK; sin ISO (%s): se omite lo del SDK\n", argv[2]);
        return 77;
    }
    prueba_sdk();
fin:
    if (fails) {
        fprintf(stderr, "test_tarjeta_disco: %d fallos\n", fails);
        return 1;
    }
    printf("test_tarjeta_disco: OK\n");
    return 0;
}
