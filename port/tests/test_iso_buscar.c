/* RKO (10/12/26 13:57) — T9.17 (A): la prueba de la búsqueda de la ISO de la app de la Vita (port/src/vita/iso_buscar.{h,c}, con la E/S POSIX de iso_fs.c).
 * Crea ISO SINTÉTICAS de pocos KB (cabecera con el ID, un DOL de 2 secciones, un FST de un fichero) en la carpeta que se le pasa y comprueba: carpetas vacías y
 * que no existen, otro ID (G4NJDA y uno que solo difiere en el 6.º byte), la buena en cada raíz, el orden de las raíces y por nombre, varias ISO, la truncada
 * (dañada), la de otra versión (otro DOL), una mala delante de una buena, cabecera corta, extensiones, el mkdir con EACCES de la Vita (simulado), el idioma,
 * el modo de prueba, las raíces de ux0/uma0/imc0 y que el sha1 esperado es el de dolload.c y config/SG4JDA/config.yml. Los mutantes de iso_buscar.c
 * (ISO_MUTANTE=N) tienen que hacerla FALLAR (ctest con WILL_FAIL).
 * Uso: test_iso_buscar DIR [dolload.c config.yml [SG4JDA.iso]]   |   test_iso_buscar --estado FICHERO ESTADO (buena|otra-id|version|danada|no-lee) */
#include <errno.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#include <unistd.h>

#include "iso_buscar.h"
#include "sha1.h"

static int fallos;
#define OK(c, ...)                                                                                                                                   \
    do {                                                                                                                                             \
        if (!(c)) fallos++, printf("FALLA %s:%d: ", __FILE__, __LINE__), printf(__VA_ARGS__), printf("\n");                                          \
    } while (0)

static void be32(uint8_t* p, uint32_t v) { p[0] = (uint8_t)(v >> 24), p[1] = (uint8_t)(v >> 16), p[2] = (uint8_t)(v >> 8), p[3] = (uint8_t)v; }

#define DOL_OFF 0x2000u
#define DOL_LEN 0x280u
#define FST_OFF 0x3000u
#define FICH_OFF 0x4000u
#define FICH_LEN 0x1000u
#define ISO_LEN (FICH_OFF + FICH_LEN)

/* el DOL sintético de la variante v (texto 0x100-0x200, datos 0x200-0x280) */
static void dol_sint(uint8_t* d, int v) {
    uint32_t i;
    memset(d, 0, DOL_LEN);
    be32(d + 0x00, 0x100), be32(d + 0x48, 0x80003100), be32(d + 0x90, 0x100);         /* texto 0 */
    be32(d + 0x1C, 0x200), be32(d + 0x48 + 0x1C, 0x80004000), be32(d + 0x90 + 0x1C, 0x80); /* datos 0 */
    for (i = 0x100; i < DOL_LEN; i++) d[i] = (uint8_t)(i * 7 + (uint32_t)v * 13);
}
static char SHA_BUENO[41];

/* escribe una ISO sintética: id, variante del DOL, tamaño final (0 = entera), largo de la cabecera (0 = entera) */
static void iso_sint(const char* ruta, const char* id, int v, uint32_t tam, uint32_t cab) {
    uint8_t* b = calloc(1, ISO_LEN);
    FILE* f;
    memcpy(b, id, 6);
    be32(b + 0x420, DOL_OFF), be32(b + 0x424, FST_OFF), be32(b + 0x428, 26), be32(b + 0x42C, 26);
    dol_sint(b + DOL_OFF, v);
    /* FST: raíz (dir, 2 entradas) + un fichero en FICH_OFF; tabla de nombres «a» */
    b[FST_OFF] = 1, be32(b + FST_OFF + 8, 2);
    be32(b + FST_OFF + 12 + 4, FICH_OFF), be32(b + FST_OFF + 12 + 8, FICH_LEN);
    b[FST_OFF + 24] = 'a';
    memset(b + FICH_OFF, 0x5A, FICH_LEN);
    f = fopen(ruta, "wb");
    if (!f) {
        printf("no puedo escribir %s: %s\n", ruta, strerror(errno));
        exit(2);
    }
    fwrite(b, 1, cab ? cab : tam ? tam : ISO_LEN, f);
    fclose(f);
    free(b);
}

#if defined(_WIN32)
/* RKO (11/12/26 19:24) — T10.2 (F10): en Windows, system() va por cmd.exe y «mkdir -p '…'» no existe: el mkdir -p, en C */
#include <errno.h>
#include <sys/stat.h>
static int mkdir_p_prueba(const char* d) {
    char r[1200];
    snprintf(r, sizeof r, "%s/", d);
    for (char* p = r + (r[0] && r[1] == ':' ? 3 : 1); *p; p++) {
        if (*p != '/' && *p != '\\') continue;
        char c = *p;
        *p = 0;
        if (mkdir(r) != 0 && errno != EEXIST) return -1;
        *p = c;
    }
    return 0;
}
#endif

static char RAIZ[400];
static void carpeta(const char* rel, char* out) {
    snprintf(out, 1024, "%s/%s", RAIZ, rel);
#if defined(_WIN32)
    if (mkdir_p_prueba(out) != 0) exit(2);
#else
    char cmd[2200];
    snprintf(cmd, sizeof cmd, "mkdir -p '%s'", out);
    if (system(cmd) != 0) exit(2);
#endif
}
static void fichero(const char* dir, const char* nombre, const char* id, int v, uint32_t tam, uint32_t cab) {
    char r[2100];
    snprintf(r, sizeof r, "%s/%s", dir, nombre);
    iso_sint(r, id, v, tam, cab);
}

static IsoBusqueda B;
static void buscar_en(const char* base) {
    char rs[ISO_RAICES_MAX][ISO_RUTA_MAX];
    const char* p[ISO_RAICES_MAX];
    int n = iso_raices(base, 0, rs), i;
    for (i = 0; i < n; i++) p[i] = rs[i];
    B.prueba = 0;
    iso_buscar(iso_fs_sistema(), p, n, SHA_BUENO, &B);
}
static const char* elegida(void) { return B.elegida >= 0 ? B.cand[B.elegida].ruta : "(ninguna)"; }
static int acaba(const char* s, const char* fin) {
    size_t a = strlen(s), b = strlen(fin);
    return a >= b && strcmp(s + a - b, fin) == 0;
}

/* el mkdir de la Vita: una carpeta que YA existe da EACCES (no EEXIST) */
static int vita_mkdir(void* ud, const char* ruta) {
    struct stat st;
    (void)ud;
    if (stat(ruta, &st) == 0) return -EACCES;
    return mkdir(ruta, 0777) == 0 ? 0 : -errno;
}

/* RKO (10/12/26 14:24) — T9.17 (A), e3: una E/S que lista al REVÉS del orden alfabético (como podría hacerlo sceIoDread) y no abre lo que se llama «*noabre*» */
typedef struct { char n[ISO_LISTA_MAX + 64][ISO_RUTA_MAX]; int es_dir[ISO_LISTA_MAX + 64]; int k; } Rev;
static Rev REV;
static void rev_cb(void* c, const char* nombre, int es_dir) {
    (void)c;
    if (REV.k < ISO_LISTA_MAX + 64) snprintf(REV.n[REV.k], ISO_RUTA_MAX, "%s", nombre), REV.es_dir[REV.k++] = es_dir;
}
static int rev_listar(void* ud, const char* dir, void (*cb)(void* c, const char* nombre, int es_dir), void* c) {
    int r, i, j;
    REV.k = 0;
    r = iso_fs_sistema()->listar(ud, dir, cb ? rev_cb : NULL, NULL);
    if (r < 0 || !cb) return r;
    for (i = 0; i < REV.k; i++) /* burbuja al revés: pocos */
        for (j = i + 1; j < REV.k; j++)
            if (strcmp(REV.n[i], REV.n[j]) < 0) {
                char t[ISO_RUTA_MAX];
                int e = REV.es_dir[i];
                memcpy(t, REV.n[i], ISO_RUTA_MAX), memcpy(REV.n[i], REV.n[j], ISO_RUTA_MAX), memcpy(REV.n[j], t, ISO_RUTA_MAX);
                REV.es_dir[i] = REV.es_dir[j], REV.es_dir[j] = e;
            }
    for (i = 0; i < REV.k; i++) cb(c, REV.n[i], REV.es_dir[i]);
    return 0;
}
static int rev_abrir(void* ud, const char* ruta) {
    if (strstr(ruta, "noabre")) return -EACCES;
    return iso_fs_sistema()->abrir(ud, ruta);
}
static IsoFs FS_REV;
static void buscar_rev(const char* base) {
    char rs[ISO_RAICES_MAX][ISO_RUTA_MAX];
    const char* p[ISO_RAICES_MAX];
    int n = iso_raices(base, 0, rs), i;
    for (i = 0; i < n; i++) p[i] = rs[i];
    FS_REV = *iso_fs_sistema();
    FS_REV.listar = rev_listar, FS_REV.abrir = rev_abrir;
    B.prueba = 0;
    iso_buscar(&FS_REV, p, n, SHA_BUENO, &B);
}

static int contiene_fichero(const char* ruta, const char* aguja) {
    FILE* f = fopen(ruta, "rb");
    static char buf[1 << 20];
    size_t n;
    if (!f) return -1;
    n = fread(buf, 1, sizeof buf - 1, f);
    fclose(f);
    buf[n] = 0;
    return strstr(buf, aguja) != NULL;
}

int main(int argc, char** argv) {
    char d[1024], iso[1024], b2[1024];
    uint8_t dol[DOL_LEN];
    static char inf[16384];
    if (argc == 4 && strcmp(argv[1], "--estado") == 0) { /* las ISO de tools/vita/iso_falsa.py, con el sha1 de verdad */
        IsoCand c;
        iso_comprobar(iso_fs_sistema(), argv[2], NULL, &c);
        printf("%s: %s (id %s, sha1 %s, %s)\n", argv[2], iso_estado_nombre(c.estado), c.id, c.sha1[0] ? c.sha1 : "-", c.motivo);
        return strcmp(iso_estado_nombre(c.estado), argv[3]) == 0 ? 0 : 1;
    }
    if (argc < 2) return printf("uso: test_iso_buscar DIR [dolload.c config.yml [SG4JDA.iso]]\n"), 2;
    snprintf(RAIZ, sizeof RAIZ, "%s", argv[1]);
    { /* la carpeta es de esta prueba; no se vacía (cada caso tiene la suya y los ficheros se reescriben) */
#if defined(_WIN32)
        if (mkdir_p_prueba(RAIZ) != 0) return 2;
#else
        char cmd[1200];
        snprintf(cmd, sizeof cmd, "mkdir -p '%s'", RAIZ);
        if (system(cmd) != 0) return 2;
#endif
    }
    dol_sint(dol, 0);
    sha1_hex(dol, DOL_LEN, SHA_BUENO);

    /* 1. carpetas que no existen y vacías */
    carpeta("c1a", d); /* (c1 de una versión vieja de la prueba tenía iso/) */
    buscar_en(d);
    OK(B.veredicto == ISO_V_NO_ENCONTRADA && B.n_cand == 0 && B.n_raices == 2, "c1: %s", iso_veredicto_nombre(B.veredicto));
    OK(B.raiz[0].err < 0 && B.raiz[0].clase == ISO_E_NOEXISTE && B.raiz[1].err == 0, "c1: raíces %d/%d", B.raiz[0].err, B.raiz[1].err);
    carpeta("c1b", d), carpeta("c1b/iso", iso);
    buscar_en(d);
    OK(B.veredicto == ISO_V_NO_ENCONTRADA && B.raiz[0].err == 0 && B.raiz[0].n_ficheros == 0, "c1 vacía");

    /* 2. otro ID: G4NJDA.iso (el del banco) y SG4JDE (solo el 6.º byte) */
    carpeta("c2", d), carpeta("c2/iso", iso);
    fichero(d, "G4NJDA.iso", "G4NJDA", 0, 0, 0);
    fichero(iso, "casi.iso", "SG4JDE", 0, 0, 0);
    buscar_en(d);
    OK(B.veredicto == ISO_V_NO_ENCONTRADA && B.n_cand == 2, "c2: %s, %d cand", iso_veredicto_nombre(B.veredicto), B.n_cand);
    OK(B.cand[0].estado == ISO_C_OTRA_ID && strcmp(B.cand[0].id, "SG4JDE") == 0, "c2: SG4JDE %s", iso_estado_nombre(B.cand[0].estado));
    OK(B.cand[1].estado == ISO_C_OTRA_ID && strcmp(B.cand[1].id, "G4NJDA") == 0, "c2: G4NJDA %s", iso_estado_nombre(B.cand[1].estado));

    /* 3. la buena en la 2.ª raíz (ux0:data/scon4/SG4JDA.iso, donde la tiene el usuario) */
    carpeta("c3", d);
    fichero(d, "G4NJDA.iso", "G4NJDA", 0, 0, 0);
    fichero(d, "SG4JDA.iso", "SG4JDA", 0, 0, 0);
    buscar_en(d);
    OK(B.veredicto == ISO_V_ENCONTRADA && acaba(elegida(), "c3/SG4JDA.iso"), "c3: %s %s", iso_veredicto_nombre(B.veredicto), elegida());
    OK(strcmp(B.cand[B.elegida].sha1, SHA_BUENO) == 0 && B.cand[B.elegida].tam == ISO_LEN, "c3: sha1/tam");

    /* 4. buena en las dos raíces: gana iso/ (el orden de las raíces) */
    carpeta("c4", d), carpeta("c4/iso", iso);
    fichero(d, "SG4JDA.iso", "SG4JDA", 0, 0, 0);
    fichero(iso, "zzz.iso", "SG4JDA", 0, 0, 0);
    buscar_en(d);
    OK(B.veredicto == ISO_V_ENCONTRADA && acaba(elegida(), "c4/iso/zzz.iso"), "c4: %s", elegida());

    /* 5. truncada (el último fichero del FST pasa del final) → dañada */
    carpeta("c5", d);
    fichero(d, "SG4JDA.iso", "SG4JDA", 0, FICH_OFF + 0x800, 0);
    buscar_en(d);
    OK(B.veredicto == ISO_V_DANADA && B.elegida == 0, "c5: %s", iso_veredicto_nombre(B.veredicto));
    /* truncada antes del DOL y cabecera corta */
    carpeta("c5b", d);
    fichero(d, "a.iso", "SG4JDA", 0, DOL_OFF + 0x40, 0);
    buscar_en(d);
    OK(B.veredicto == ISO_V_DANADA, "c5b: %s", iso_veredicto_nombre(B.veredicto));
    carpeta("c5c", d);
    fichero(d, "a.iso", "SG4JDA", 0, 0, 0x100);
    buscar_en(d);
    OK(B.veredicto == ISO_V_DANADA && strstr(B.cand[0].motivo, "cabecera corta"), "c5c: %s %s", iso_veredicto_nombre(B.veredicto), B.cand[0].motivo);

    /* 6. otra versión (otro DOL) → versión equivocada, con el sha1 leído */
    carpeta("c6", d);
    fichero(d, "SG4JDA.iso", "SG4JDA", 1, 0, 0);
    buscar_en(d);
    OK(B.veredicto == ISO_V_VERSION && B.cand[0].sha1[0] && strcmp(B.cand[0].sha1, SHA_BUENO) != 0, "c6: %s", iso_veredicto_nombre(B.veredicto));

    /* 7. una mala delante de una buena (misma raíz, por nombre) → la buena; y entre raíces */
    carpeta("c7", d), carpeta("c7/iso", iso);
    fichero(iso, "a_vieja.iso", "SG4JDA", 1, 0, 0);
    fichero(iso, "b_buena.iso", "SG4JDA", 0, 0, 0);
    buscar_en(d);
    OK(B.veredicto == ISO_V_ENCONTRADA && acaba(elegida(), "b_buena.iso"), "c7: %s %s", iso_veredicto_nombre(B.veredicto), elegida());
    carpeta("c7b", d), carpeta("c7b/iso", iso);
    fichero(iso, "rota.iso", "SG4JDA", 0, FICH_OFF + 1, 0);
    fichero(d, "buena.iso", "SG4JDA", 0, 0, 0);
    buscar_en(d);
    OK(B.veredicto == ISO_V_ENCONTRADA && acaba(elegida(), "c7b/buena.iso"), "c7b: %s", elegida());
    /* dos malas: el veredicto es el de la primera (versión antes que dañada) */
    carpeta("c7c", d), carpeta("c7c/iso", iso);
    fichero(iso, "a.iso", "SG4JDA", 2, 0, 0);
    fichero(d, "b.iso", "SG4JDA", 0, FICH_OFF + 1, 0);
    buscar_en(d);
    OK(B.veredicto == ISO_V_VERSION && B.elegida == 0, "c7c: %s %d", iso_veredicto_nombre(B.veredicto), B.elegida);

    /* 8. varias buenas en la misma carpeta: la primera por nombre */
    carpeta("c8", d), carpeta("c8/iso", iso);
    fichero(iso, "m.iso", "SG4JDA", 0, 0, 0);
    fichero(iso, "b.iso", "SG4JDA", 0, 0, 0);
    fichero(iso, "x.iso", "SG4JDA", 0, 0, 0);
    buscar_en(d);
    OK(B.veredicto == ISO_V_ENCONTRADA && acaba(elegida(), "c8/iso/b.iso") && B.n_cand == 1, "c8: %s", elegida());

    /* 9. extensiones: .ISO y .gcm sí; .isox, .txt y una carpeta «d.iso» no */
    OK(iso_es_candidato("A.ISO") && iso_es_candidato("b.gcm") && iso_es_candidato("c.GcM"), "ext sí");
    OK(!iso_es_candidato("a.isox") && !iso_es_candidato("iso") && !iso_es_candidato(".iso") && !iso_es_candidato("a.txt"), "ext no");
    carpeta("c9", d), carpeta("c9/iso", iso), carpeta("c9/iso/d.iso", b2);
    fichero(iso, "JUEGO.GCM", "SG4JDA", 0, 0, 0);
    fichero(iso, "nota.txt", "SG4JDA", 0, 0, 0);
    buscar_en(d);
    OK(B.veredicto == ISO_V_ENCONTRADA && acaba(elegida(), "JUEGO.GCM") && B.raiz[0].n_ficheros == 1, "c9: %s %d", elegida(), B.raiz[0].n_ficheros);

    /* 10. carpetas: mkdir -p normal y con el EACCES de la Vita */
    {
        IsoFs v = *iso_fs_sistema();
        char r[1024];
        struct stat st;
        snprintf(r, sizeof r, "%s/c10/data/scon4/iso", RAIZ);
        OK(iso_carpeta(iso_fs_sistema(), r) == 0 && stat(r, &st) == 0 && S_ISDIR(st.st_mode), "c10 mkdir -p");
        OK(iso_carpeta(iso_fs_sistema(), r) == 0, "c10 otra vez");
        v.mkdir = vita_mkdir;
        OK(iso_carpeta(&v, r) == 0, "c10 EACCES de una que existe");
        snprintf(r, sizeof r, "%s/c10/data/scon4/registros", RAIZ);
        OK(iso_carpeta(&v, r) == 0 && stat(r, &st) == 0, "c10 EACCES en los tramos y una nueva al final");
        snprintf(r, sizeof r, "%s/c10/fichero", RAIZ);
        iso_sint(r, "SG4JDA", 0, 0, 0x10);
        snprintf(r, sizeof r, "%s/c10/fichero/sub", RAIZ);
        OK(iso_carpeta(&v, r) != 0, "c10 un fichero en medio tiene que fallar");
    }

    /* 11. idioma */
    OK(iso_idioma(3, -1) == ISO_ES && iso_idioma(1, -1) == ISO_EN && iso_idioma(2, -1) == ISO_EN && iso_idioma(0, -1) == ISO_EN && iso_idioma(18, -1) == ISO_EN,
       "idioma");
    OK(iso_idioma(1, ISO_ES) == ISO_ES && iso_idioma(3, ISO_EN) == ISO_EN, "idioma forzado");
    OK(strcmp(iso_txt(ISO_ES, T_START), "Pulsa START para salir") == 0 && strcmp(iso_txt(ISO_EN, T_START), "Press START to exit") == 0, "textos");
    {
        int k, vacios = 0;
        for (k = 0; k < T_N_TEXTOS; k++) vacios += !iso_txt(ISO_ES, k)[0] || !iso_txt(ISO_EN, k)[0];
        OK(vacios == 0, "textos vacíos: %d", vacios);
    }

    /* 12. modo de prueba y raíces */
    {
        int idi = 7;
        char rs[ISO_RAICES_MAX][ISO_RUTA_MAX], r[1200];
        FILE* f;
        carpeta("c12", d);
        snprintf(r, sizeof r, "%s/pruebas/modo_prueba.txt", d);
        remove(r); /* el de una pasada anterior (es un fichero de esta prueba) */
        OK(iso_modo_prueba(iso_fs_sistema(), d, &idi) == 0 && idi == -1, "sin modo de prueba");
        carpeta("c12/pruebas", b2);
        snprintf(r, sizeof r, "%s/modo_prueba.txt", b2);
        f = fopen(r, "w");
        fputs("# hola\n idioma=en\n", f), fclose(f);
        OK(iso_modo_prueba(iso_fs_sistema(), d, &idi) == 1 && idi == ISO_EN, "modo de prueba en: %d", idi);
        f = fopen(r, "w"), fputs("", f), fclose(f);
        OK(iso_modo_prueba(iso_fs_sistema(), d, &idi) == 1 && idi == -1, "modo de prueba vacío");
        OK(iso_raices(d, 1, rs) == 2 && acaba(rs[0], "c12/pruebas/iso") && acaba(rs[1], "c12/pruebas"), "raíces de prueba");
        OK(iso_raices("ux0:data/scon4", 0, rs) == 4 && strcmp(rs[0], "ux0:data/scon4/iso") == 0 && strcmp(rs[1], "ux0:data/scon4") == 0 &&
               strcmp(rs[2], "uma0:data/scon4/iso") == 0 && strcmp(rs[3], "imc0:data/scon4/iso") == 0,
           "raíces de la Vita");
        /* en modo de prueba no se mira la raíz de verdad */
        fichero(d, "SG4JDA.iso", "SG4JDA", 0, 0, 0);
        {
            const char* p[2] = {rs[0], rs[1]};
            iso_raices(d, 1, rs);
            B.prueba = 1;
            iso_buscar(iso_fs_sistema(), p, 2, SHA_BUENO, &B);
            OK(B.veredicto == ISO_V_NO_ENCONTRADA && B.prueba == 1, "prueba: %s", iso_veredicto_nombre(B.veredicto));
        }
    }

    /* 13. informe y textos de raíces */
    carpeta("c3", d);
    buscar_en(d);
    iso_informe(&B, inf, sizeof inf);
    OK(strstr(inf, "ENCONTRADA") && strstr(inf, "<- ELEGIDA") && strstr(inf, "otra-id"), "informe:\n%s", inf);
    {
        IsoRaizRes r;
        char l[400];
        memset(&r, 0, sizeof r);
        snprintf(r.dir, sizeof r.dir, "uma0:data/scon4/iso");
        r.err = (int)0x80010002u, r.clase = ISO_E_NOEXISTE, r.disp_err = (int)0x80010013u, r.disp_clase = ISO_E_NODISP;
        iso_raiz_txt(ISO_ES, &r, l, sizeof l);
        OK(strstr(l, "no montado") && strstr(l, "0x80010013"), "raíz uma0: %s", l);
        r.disp_err = 0, r.disp_clase = 0;
        iso_raiz_txt(ISO_EN, &r, l, sizeof l);
        OK(strstr(l, "readable, but"), "raíz uma0 en: %s", l);
        r.disp_err = (int)0x80010001u, r.disp_clase = ISO_E_PERMISO;
        iso_raiz_txt(ISO_ES, &r, l, sizeof l);
        OK(strstr(l, "sin permiso"), "raíz permiso: %s", l);
    }

    /* 13b. el sondeo de uma0/imc0 (e2): en el PC (sin «ux0:») no hay; los textos */
    {
        IsoSondeo so[2];
        char l[200];
        OK(iso_sondear(iso_fs_sistema(), RAIZ, so) == 0, "sondeo en el PC");
        memset(so, 0, sizeof so);
        snprintf(so[0].disp, sizeof so[0].disp, "uma0:");
        so[0].err_disp = (int)0x80010001u, so[0].clase_disp = ISO_E_PERMISO;
        iso_sondeo_txt(ISO_ES, &so[0], l, sizeof l);
        OK(strcmp(l, "uma0: sin permiso (app safe) (0x80010001)") == 0, "sondeo: %s", l);
        so[0].err_disp = 0, so[0].err_dir = (int)0x80010002u;
        iso_sondeo_txt(ISO_EN, &so[0], l, sizeof l);
        OK(strcmp(l, "uma0: readable (no data/scon4/iso)") == 0, "sondeo en: %s", l);
        so[0].err_disp = (int)0x80020001u, so[0].clase_disp = ISO_E_OTRO;
        iso_sondeo_txt(ISO_ES, &so[0], l, sizeof l);
        OK(strcmp(l, "uma0: error 0x80020001") == 0, "sondeo otro: %s", l);
    }

    /* 16 (e3, R1). el tope por raíz: 20 de otro juego en iso/ no esconden la buena suelta en la raíz 2; y se ordena antes de cortar (lectura al revés) */
    {
        char nm[64];
        int k;
        carpeta("c16", d), carpeta("c16/iso", iso);
        for (k = 0; k < 20; k++) snprintf(nm, sizeof nm, "z%02d.iso", k), fichero(iso, nm, "G4NJDA", 0, 0, 0);
        fichero(d, "SG4JDA.iso", "SG4JDA", 0, 0, 0);
        buscar_en(d);
        OK(B.veredicto == ISO_V_ENCONTRADA && acaba(elegida(), "c16/SG4JDA.iso") && B.raiz[0].n_ficheros == 20, "c16: %s %s %d", iso_veredicto_nombre(B.veredicto),
           elegida(), B.raiz[0].n_ficheros);
        carpeta("c16b", d), carpeta("c16b/iso", iso);
        for (k = 0; k < 40; k++) snprintf(nm, sizeof nm, "z%02d.iso", k), fichero(iso, nm, "G4NJDA", 0, 0, 0);
        fichero(iso, "a_buena.iso", "SG4JDA", 0, 0, 0);
        buscar_rev(d);
        OK(B.veredicto == ISO_V_ENCONTRADA && acaba(elegida(), "c16b/iso/a_buena.iso") && B.n_cand == 1, "c16b: %s %s", iso_veredicto_nombre(B.veredicto), elegida());
    }
    /* 17 (e3, R2). ID SG4JDA y la cabecera a ceros (DOL/FST en 0) → dañada, no «versión» */
    {
        char r[1200];
        FILE* f;
        static uint8_t z[0x2000];
        carpeta("c17", d);
        snprintf(r, sizeof r, "%s/cero.iso", d);
        memset(z, 0, sizeof z), memcpy(z, "SG4JDA", 6);
        f = fopen(r, "wb"), fwrite(z, 1, sizeof z, f), fclose(f);
        buscar_en(d);
        OK(B.veredicto == ISO_V_DANADA && strstr(B.cand[0].motivo, "dentro de"), "c17: %s %s", iso_veredicto_nombre(B.veredicto), B.cand[0].motivo);
    }
    /* 18 (e3, R3). la que no se abre: «no se lee (0x…)», no «ID -» */
    {
        char l[600];
        carpeta("c18", d);
        fichero(d, "noabre.iso", "SG4JDA", 0, 0, 0);
        buscar_rev(d);
        OK(B.veredicto == ISO_V_NO_ENCONTRADA && B.n_cand == 1 && B.cand[0].estado == ISO_C_NO_LEE, "c18: %s", iso_veredicto_nombre(B.veredicto));
        iso_cand_txt(ISO_ES, &B.cand[0], l, sizeof l);
        OK(strstr(l, "no se lee, 0x") && !strstr(l, "ID"), "c18 es: %s", l);
        iso_cand_txt(ISO_EN, &B.cand[0], l, sizeof l);
        OK(strstr(l, "unreadable, 0x"), "c18 en: %s", l);
        carpeta("c3", d);
        buscar_en(d);
        iso_cand_txt(ISO_ES, &B.cand[0], l, sizeof l);
        OK(acaba(l, "G4NJDA.iso (ID G4NJDA)"), "c18 otro: %s", l);
    }

    /* 14. el sha1 esperado es el de dolload.c y el de config/SG4JDA/config.yml */
    if (argc >= 4) {
        OK(contiene_fichero(argv[2], "\"" ISO_SHA1_210 "\"") == 1, "%s no tiene %s", argv[2], ISO_SHA1_210);
        OK(contiene_fichero(argv[3], "hash: " ISO_SHA1_210) == 1, "%s no tiene %s", argv[3], ISO_SHA1_210);
    }
    /* 15. la ISO de verdad (si está): buena con el sha1 de verdad */
    if (argc >= 5) {
        IsoCand c;
        if (access(argv[4], R_OK) == 0) {
            iso_comprobar(iso_fs_sistema(), argv[4], NULL, &c);
            OK(c.estado == ISO_C_BUENA && strcmp(c.sha1, ISO_SHA1_210) == 0, "ISO de verdad: %s %s %s", iso_estado_nombre(c.estado), c.sha1, c.motivo);
            printf("ISO de verdad %s: %s, %llu bytes\n", argv[4], iso_estado_nombre(c.estado), (unsigned long long)c.tam);
        } else
            printf("ISO de verdad %s: no está (se salta)\n", argv[4]);
    }
    printf("%s: %d fallos\n", fallos ? "MAL" : "BIEN", fallos);
    return fallos ? 1 : 0;
}
