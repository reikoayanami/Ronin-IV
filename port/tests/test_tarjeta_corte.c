/* RKO (08/12/26 11:29) — T9.15 (B): los cortes simulados de un guardado (ADR 008, T9.15, Hecho 4c). Cierra el «proceso» (un hijo con fork y
 * _exit, como cerrar la app) en CADA punto de E/S del volcado de la carpeta GCI (os/tarjeta.h, gos_tarjeta_corte_es: la N-ésima llamada a
 * falla() de tarjeta.c sale con 80 + etapa) y, al arrancar otra vez (gos_tarjeta_fijar en el padre, que hace recuperar_bak), mira que la
 * partida es la VIEJA o la NUEVA entera, nunca ROTA (que falte, esté a medias o no cargue), que el otro fichero de la carpeta sigue intacto y
 * que el guardado siguiente (sin corte) sale bien. Y el doble corte: tras cada corte, otro corte en cada punto de E/S del arranque siguiente
 * (la recuperación del .bak) y luego un arranque limpio.
 * Casos: 1 sobrescribir (la partida existe), 2 crear (no existe), 3 borrar (pasa a .deleted), 4 borrar con un .bak viejo al lado (RKO 08/12/26
 * 12:55 — T9.15 (B), el hallazgo 1 de R: la nueva en X.gci y la vieja en X.gci.bak; tras borrar, la partida no puede volver, y menos la vieja).
 * Se compila dos veces: con la secuencia del PC (tmp + fsync + rename) y con -DTARJETA_SECUENCIA_BAK (la de la Vita: .bak, rename que no
 * sobrescribe; A, tarjeta.c). Uso: test_tarjeta_corte CARPETA [--espera-rota]  (con --espera-rota, el mutante: pasa si sale ALGUNA rota).
 * Salida: una fila por corte «caso N etapa resultado sobrantes» y el resumen. Escribe solo en CARPETA. */
#include <dirent.h>
#include <errno.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#include <sys/wait.h>
#include <unistd.h>

#include "os/tarjeta.h"

#define SECTOR 0x2000u
#define MAX_CORTES 400

static char base[1024], dir[1100];
static u8 *vieja, *nueva, *otra;
static u32 lv, ln, lo;
static int rotas, filas, fallos;

static u8* gci_sintetico(const char* juego, const char* comp, const char* nombre, u16 nb, u8 semilla, u32* len) {
    u8* g = calloc(1, TARJETA_DENTRY + (size_t)nb * SECTOR);
    u32 i;
    memset(g, 0xFF, TARJETA_DENTRY);
    memcpy(g, juego, 4), memcpy(g + 4, comp, 2), g[6] = 0xFF, g[7] = 0;
    memset(g + 8, 0, 32), memcpy(g + 8, nombre, strlen(nombre));
    g[0x28] = g[0x29] = g[0x2A] = 0, g[0x2B] = semilla;
    g[0x34] = 4, g[0x35] = 0;
    g[0x36] = g[0x37] = 0xFF;
    g[0x38] = (u8)(nb >> 8), g[0x39] = (u8)nb;
    for (i = 0; i < (u32)nb * SECTOR; i++) g[TARJETA_DENTRY + i] = (u8)(i * 13 + semilla * 7 + (i >> 9));
    *len = TARJETA_DENTRY + (u32)nb * SECTOR;
    return g;
}

static void escribir(const char* nombre, const u8* p, u32 l) {
    char r[1400];
    FILE* f;
    snprintf(r, sizeof r, "%s/%s", dir, nombre);
    f = fopen(r, "wb");
    if (f == NULL || fwrite(p, 1, l, f) != l || fclose(f) != 0) {
        fprintf(stderr, "test_tarjeta_corte: no se puede escribir %s\n", r);
        exit(2);
    }
}

/* la carpeta, de cero, con lo de antes del guardado (vieja o no, y siempre el otro fichero) */
static void preparar_(int con_vieja, int bak_viejo);
static void preparar(int con_vieja) { preparar_(con_vieja, 0); }
static void preparar_(int con_vieja, int bak_viejo) {
    char r[1400], nom[256];
    DIR* d;
    struct dirent* de;
    int i;
    mkdir(dir, 0777);
    for (i = 0; i < 2; i++) { /* vaciarla: solo ficheros que esta prueba crea, dentro de CARPETA (unlink, no rm) */
        d = opendir(dir);
        if (d == NULL) break;
        while ((de = readdir(d)) != NULL) {
            if (de->d_name[0] == '.') continue;
            snprintf(r, sizeof r, "%s/%s", dir, de->d_name);
            unlink(r);
        }
        closedir(d);
    }
    tarjeta_nombre_gci(otra, nom, sizeof nom);
    escribir(nom, otra, lo);
    if (bak_viejo) { /* RKO (08/12/26 12:55) — T9.15 (B): caso 4: la NUEVA en su sitio y la VIEJA en un .bak sobrante (corte en «borrar-bak») */
        tarjeta_nombre_gci(nueva, nom, sizeof nom);
        escribir(nom, nueva, ln);
        strcat(nom, ".bak");
        escribir(nom, vieja, lv);
    } else if (con_vieja) {
        tarjeta_nombre_gci(vieja, nom, sizeof nom);
        escribir(nom, vieja, lv);
    }
}

/* el mismo .gci salvo el primer bloque de la entrada (+0x36: lo pone la tarjeta al cargar o al crear) */
static int igual(const u8* g, u32 gl, const u8* r, u32 rl) {
    return g && gl == rl && memcmp(g, r, 0x36) == 0 && memcmp(g + 0x38, r + 0x38, rl - 0x38) == 0;
}

static int buscar(const u8* img, u32 len, const u8* id, TarjetaFichero* fs, int n) {
    int k;
    (void)img, (void)len;
    for (k = 0; k < n; k++)
        if (memcmp(fs[k].dentry, id, 6) == 0 && memcmp(fs[k].dentry + 8, id + 8, 32) == 0) return k;
    return -1;
}

/* el guardado de un caso, en el hijo: arranca con la carpeta, cambia la imagen como el juego y avisa del fin de la operación */
static void guardar(int caso, long corte) {
    char err[200];
    u8* img;
    u32 len;
    TarjetaFichero fs[TARJETA_MAX_FICHEROS];
    int n, k;
    gos_tarjeta_corte_es(corte);
    gos_tarjeta_trozo_es(4096); /* la secuencia .bak escribe en trozos: cortes con el .tmp a medias (la del PC, de una vez) */
    if (gos_tarjeta_fijar(TARJETA_GCI, dir) != 0) _exit(3);
    img = gos_tarjeta_imagen(0, &len);
    if (img == NULL) _exit(3);
    n = tarjeta_listar(img, len, fs, err, sizeof err);
    k = buscar(img, len, vieja, fs, n);
    if (caso == 4) caso = 3; /* T9.15 (B): el caso 4 borra, como el 3 (lo que cambia es la carpeta de partida) */
    if (caso != 2 && (k < 0 || tarjeta_quitar(img, len, fs[k].slot, err, sizeof err) != 0)) _exit(3);
    if (caso != 3 && tarjeta_anadir_gci(img, len, nueva, ln, err, sizeof err) != 0) _exit(3);
    tarjeta_marcar_sucia(0);
    tarjeta_operacion_acabada(0);
    exit(0); /* el atexit de tarjeta.c: sin nada pendiente, no escribe */
}

/* arrancar otra vez (con un corte posible en la recuperación) en un hijo; 0 si acaba, 80+etapa si se corta */
static int hijo(int caso, long corte, int solo_arrancar) {
    pid_t p = fork();
    int st;
    if (p == 0) {
        if (solo_arrancar) {
            gos_tarjeta_corte_es(corte);
            _exit(gos_tarjeta_fijar(TARJETA_GCI, dir) == 0 ? 0 : 3);
        }
        guardar(caso, corte);
    }
    if (p < 0 || waitpid(p, &st, 0) != p || !WIFEXITED(st)) return -1;
    return WEXITSTATUS(st);
}

/* lo que hay en la carpeta para la partida: 'V' vieja, 'N' nueva, '-' sin ella (= vieja en crear, nueva en borrar), 'R' rota */
static char estado(const char** motivo, char* sobrantes, size_t ns) {
    char err[200];
    u8* img;
    u32 len, gl;
    TarjetaFichero fs[TARJETA_MAX_FICHEROS];
    int n, k;
    u8* g;
    char r = 'R';
    DIR* d;
    struct dirent* de;

    sobrantes[0] = '\0';
    if ((d = opendir(dir)) != NULL) {
        while ((de = readdir(d)) != NULL) {
            size_t l = strlen(de->d_name);
            if (l > 4 && (strcmp(de->d_name + l - 4, ".tmp") == 0 || strcmp(de->d_name + l - 4, ".bak") == 0))
                snprintf(sobrantes + strlen(sobrantes), ns - strlen(sobrantes), "%s%s", sobrantes[0] ? "," : "", de->d_name + l - 4);
        }
        closedir(d);
    }
    *motivo = "";
    if (gos_tarjeta_fijar(TARJETA_GCI, dir) != 0) {
        *motivo = "no carga";
        return 'R';
    }
    img = gos_tarjeta_imagen(0, &len);
    n = img ? tarjeta_listar(img, len, fs, err, sizeof err) : -1;
    if (n < 0) {
        *motivo = "imagen sin directorio";
        goto fin;
    }
    k = buscar(img, len, otra, fs, n); /* el otro fichero, intacto */
    g = k < 0 ? NULL : tarjeta_gci_de(img, len, &fs[k], &gl);
    if (!igual(g, gl, otra, lo)) {
        *motivo = "el otro fichero cambió";
        free(g);
        goto fin;
    }
    free(g);
    k = buscar(img, len, vieja, fs, n);
    if (k < 0) {
        r = '-';
        goto fin;
    }
    g = tarjeta_gci_de(img, len, &fs[k], &gl);
    if (igual(g, gl, vieja, lv)) r = 'V';
    else if (igual(g, gl, nueva, ln)) r = 'N';
    else *motivo = "partida a medias";
    free(g);
fin:
    gos_tarjeta_fijar(TARJETA_NO, NULL);
    return r;
}

static const char* nombre_res(int caso, char e) {
    if (caso == 4) return e == 'N' ? "VIEJA" : e == '-' ? "NUEVA" : e == 'V' ? "ROTA (RESUCITA la de antes del .bak)" : "ROTA"; /* T9.15 (B) */
    if (e == 'V' || (e == '-' && caso == 2)) return "VIEJA";
    if (e == 'N' || (e == '-' && caso == 3)) return "NUEVA";
    return "ROTA";
}

static void fila(int caso, const char* que, long n, int rc, char e, const char* motivo, const char* sobr) {
    const char* res = nombre_res(caso, e);
    if (strncmp(res, "ROTA", 4) == 0) rotas++;
    filas++;
    printf("%d\t%s\t%ld\t%s%d\t%s%s%s\t%s\n", caso, que, n, rc >= 80 ? "etapa " : "rc ", rc >= 80 ? rc - 80 : rc, res, motivo[0] ? ": " : "",
           motivo, sobr[0] ? sobr : "-");
}

static void probar(int caso) {
    long n, m;
    int rc, rc2, total = 0;
    char e, sobr[64], sobr2[64];
    const char* mot;

    for (n = 1; n < MAX_CORTES; n++) {
        preparar_(caso != 2, caso == 4);
        rc = hijo(caso, n, 0);
        if (rc == 0) break; /* ya no se llega al N-ésimo punto: todos probados */
        if (rc < 80) {
            fprintf(stderr, "FALLO caso %d corte %ld: el hijo sale con %d\n", caso, n, rc);
            fallos++;
            return;
        }
        total++;
        e = estado(&mot, sobr, sizeof sobr); /* arrancar otra vez: la recuperación y lo que queda */
        fila(caso, "corte", n, rc, e, mot, sobr);
        /* el guardado siguiente, sin corte, sale bien desde lo que haya quedado */
        if (caso != 3 && caso != 4) {
            rc2 = hijo(caso == 2 && e == 'N' ? 1 : caso, 0, 0);
            e = estado(&mot, sobr, sizeof sobr);
            if (rc2 != 0 || e != 'N') {
                fprintf(stderr, "FALLO caso %d corte %ld: el guardado siguiente da rc=%d %c %s\n", caso, n, rc2, e, mot);
                fallos++;
            }
        }
        /* el doble corte: el mismo corte n y otro en el punto m del arranque siguiente (la recuperación); luego, un arranque limpio */
        for (m = 1; m < MAX_CORTES; m++) {
            preparar_(caso != 2, caso == 4);
            if (hijo(caso, n, 0) != rc) {
                fprintf(stderr, "FALLO caso %d: el corte %ld no se repite igual\n", caso, n);
                fallos++;
                break;
            }
            rc2 = hijo(caso, m, 1);
            if (rc2 == 0) break; /* el arranque ya no llega al punto m */
            if (rc2 < 80) {
                fprintf(stderr, "FALLO caso %d corte %ld+%ld: el arranque sale con %d\n", caso, n, m, rc2);
                fallos++;
                break;
            }
            e = estado(&mot, sobr2, sizeof sobr2);
            fila(caso, "corte+arranque", n * 1000 + m, rc2, e, mot, sobr2);
        }
    }
    preparar_(caso != 2, caso == 4);
    rc = hijo(caso, 0, 0);
    e = estado(&mot, sobr, sizeof sobr);
    fila(caso, "sin corte", 0, rc, e, mot, sobr);
    if (strcmp(nombre_res(caso, e), "NUEVA") != 0) {
        fprintf(stderr, "FALLO caso %d: sin corte no sale la nueva\n", caso);
        fallos++;
    }
    printf("# caso %d: %d puntos de E/S cortados\n", caso, total);
    if (total == 0) {
        fprintf(stderr, "FALLO caso %d: ningún punto de E/S (¿falta el contador del corte?)\n", caso);
        fallos++;
    }
}

int main(int argc, char** argv) {
    int espera_rota = argc > 2 && strcmp(argv[2], "--espera-rota") == 0;
    if (argc < 2) {
        fprintf(stderr, "uso: test_tarjeta_corte CARPETA [--espera-rota]\n");
        return 2;
    }
    mkdir(argv[1], 0777);
    if (realpath(argv[1], base) == NULL) return 2;
    snprintf(dir, sizeof dir, "%s/A", base);
    vieja = gci_sintetico("SG4J", "DA", "SNARUTO4_DATA_sys", 2, 1, &lv);
    nueva = gci_sintetico("SG4J", "DA", "SNARUTO4_DATA_sys", 2, 2, &ln);
    otra = gci_sintetico("G3NJ", "DA", "OTRO", 3, 3, &lo);
    setvbuf(stdout, NULL, _IOLBF, 0);
#if defined(TARJETA_SECUENCIA_BAK)
    printf("# secuencia: .bak (la de la Vita, compilada en el PC)\n");
#else
    printf("# secuencia: tmp + fsync + rename (PC)\n");
#endif
    printf("# caso\tqué\tN\tdónde\tresultado\tsobrantes\n");
    probar(1);
    probar(2);
    probar(3);
    probar(4); /* T9.15 (B, tras el hallazgo 1 de R): borrar con un .bak viejo al lado no resucita la partida */
    printf("# %d filas, %d rotas, %d fallos\n", filas, rotas, fallos);
    if (espera_rota) {
        printf("test_tarjeta_corte: mutante %s\n", rotas ? "DETECTADO (sale rota)" : "NO detectado");
        return rotas ? 0 : 1;
    }
    if (fallos || rotas) {
        fprintf(stderr, "test_tarjeta_corte: %d fallos, %d rotas\n", fallos, rotas);
        return 1;
    }
    printf("test_tarjeta_corte: OK\n");
    return 0;
}
