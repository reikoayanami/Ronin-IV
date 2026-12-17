/* RKO (10/12/26 13:54) — T9.17 (A): la búsqueda de la ISO de SCON4 (iso_buscar.h dice qué y por qué). C portable: lo compila la app de la Vita y la
 * prueba del PC (port/tests/test_iso_buscar.c). ISO_MUTANTE=N (solo las pruebas de mutantes de ctest) mete el fallo N: cada uno lo tiene que pillar la prueba. */
#include "iso_buscar.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "sha1.h"

#ifndef ISO_MUTANTE
#define ISO_MUTANTE 0
#endif

static uint32_t be32(const uint8_t* p) { return (uint32_t)p[0] << 24 | (uint32_t)p[1] << 16 | (uint32_t)p[2] << 8 | p[3]; }

static void copia(char* d, size_t n, const char* s) {
    size_t k = strlen(s);
    if (k >= n) k = n - 1;
    memcpy(d, s, k);
    d[k] = 0;
}

int iso_raices(const char* base, int prueba, char raices[ISO_RAICES_MAX][ISO_RUTA_MAX]) {
    if (prueba) {
        snprintf(raices[0], ISO_RUTA_MAX, "%s/pruebas/iso", base);
        snprintf(raices[1], ISO_RUTA_MAX, "%s/pruebas", base);
        return 2;
    }
#if ISO_MUTANTE == 3 /* mutante: los .iso sueltos de ux0:data/scon4 antes que iso/ */
    snprintf(raices[0], ISO_RUTA_MAX, "%s", base);
    snprintf(raices[1], ISO_RUTA_MAX, "%s/iso", base);
#else
    snprintf(raices[0], ISO_RUTA_MAX, "%s/iso", base);
    snprintf(raices[1], ISO_RUTA_MAX, "%s", base);
#endif
    /* uma0/imc0: la misma carpeta relativa que en ux0 (data/scon4/iso), si BASE es «ux0:…»; en el PC (sin «:») no hay más raíces */
    if (strncmp(base, "ux0:", 4) == 0) {
        snprintf(raices[2], ISO_RUTA_MAX, "uma0:%s/iso", base + 4);
        snprintf(raices[3], ISO_RUTA_MAX, "imc0:%s/iso", base + 4);
        return 4;
    }
    return 2;
}

/* lee un fichero pequeño entero (hasta n-1 bytes) y lo termina en 0; -1 si no existe */
static int leer_pequeno(const IsoFs* fs, const char* ruta, char* buf, uint32_t n) {
    int fd = fs->abrir(fs->ud, ruta);
    int64_t r;
    if (fd < 0) return -1;
    r = fs->leer(fs->ud, fd, 0, buf, n - 1);
    fs->cerrar(fs->ud, fd);
    if (r < 0) r = 0;
    buf[r] = 0;
    return (int)r;
}

int iso_modo_prueba(const IsoFs* fs, const char* base, int* idioma) {
    char ruta[ISO_RUTA_MAX], txt[512];
    const char* p;
    snprintf(ruta, sizeof ruta, "%s/pruebas/modo_prueba.txt", base);
    *idioma = -1;
    if (leer_pequeno(fs, ruta, txt, sizeof txt) < 0) return 0;
    for (p = txt; p && *p; p = strchr(p, '\n') ? strchr(p, '\n') + 1 : NULL) {
        while (*p == ' ' || *p == '\t') p++;
        if (strncmp(p, "idioma=", 7) == 0) {
            if (strncmp(p + 7, "es", 2) == 0) *idioma = ISO_ES;
            else if (strncmp(p + 7, "en", 2) == 0) *idioma = ISO_EN;
        }
    }
    return 1;
}

int iso_es_candidato(const char* nombre) {
    size_t k = strlen(nombre);
    char e[5];
    int i;
    if (k < 5) return 0;
    for (i = 0; i < 4; i++) {
        char ch = nombre[k - 4 + i];
        e[i] = (char)(ch >= 'A' && ch <= 'Z' ? ch - 'A' + 'a' : ch);
    }
    e[4] = 0;
    return strcmp(e, ".iso") == 0 || strcmp(e, ".gcm") == 0;
}

static void danada(IsoCand* c, int err, const char* fmt, unsigned a, unsigned b) {
    c->estado = ISO_C_DANADA;
    c->err = err;
    snprintf(c->motivo, sizeof c->motivo, fmt, a, b);
}

/* lee exactamente n bytes en off; 0 = bien */
static int leer_justo(const IsoFs* fs, int fd, uint64_t off, void* buf, uint32_t n, int* err) {
    int64_t r = fs->leer(fs->ud, fd, off, buf, n);
    *err = r < 0 ? (int)r : 0;
    return r == (int64_t)n ? 0 : -1;
}

void iso_comprobar(const IsoFs* fs, const char* ruta, const char* sha1, IsoCand* c) {
    uint8_t hdr[0x440], dh[0x100];
    uint8_t *dol = NULL, *fst = NULL;
    uint32_t dol_off, fst_off, fst_size, n_ent, i;
    uint64_t dol_len = 0x100;
    int64_t r;
    int fd, err = 0;

    memset(c, 0, sizeof *c);
    copia(c->ruta, sizeof c->ruta, ruta);
    if (sha1 == NULL) sha1 = ISO_SHA1_210;
    fd = fs->abrir(fs->ud, ruta);
    if (fd < 0) {
        c->estado = ISO_C_NO_LEE, c->err = fd;
        snprintf(c->motivo, sizeof c->motivo, "no se abre");
        return;
    }
    r = fs->tam(fs->ud, fd);
    c->tam = r > 0 ? (uint64_t)r : 0;
    r = fs->leer(fs->ud, fd, 0, hdr, sizeof hdr);
    if (r < 6) {
        c->estado = r < 0 ? ISO_C_NO_LEE : ISO_C_OTRA_ID, c->err = r < 0 ? (int)r : 0;
        snprintf(c->motivo, sizeof c->motivo, r < 0 ? "no se lee la cabecera" : "menos de 6 bytes");
        goto fin;
    }
    for (i = 0; i < 6; i++) c->id[i] = (char)(hdr[i] >= 0x20 && hdr[i] < 0x7F ? hdr[i] : '?');
    c->id[6] = 0;
#if ISO_MUTANTE == 1 /* mutante: solo 5 bytes del ID */
    if (memcmp(hdr, ISO_ID, 5) != 0) {
#else
    if (memcmp(hdr, ISO_ID, 6) != 0) {
#endif
        c->estado = ISO_C_OTRA_ID;
        snprintf(c->motivo, sizeof c->motivo, "ID %s", c->id);
        goto fin;
    }
    if (r < (int64_t)sizeof hdr) {
        danada(c, 0, "cabecera corta (%u de %u bytes)", (unsigned)r, (unsigned)sizeof hdr);
        goto fin;
    }
    dol_off = be32(hdr + 0x420), fst_off = be32(hdr + 0x424), fst_size = be32(hdr + 0x428);
#if ISO_MUTANTE != 12 /* RKO (10/12/26 14:24) — T9.17 (A), e3 (R2): el DOL y el FST no pueden estar DENTRO de la cabecera (una cabecera a ceros: dañada, no «otra versión») */
    if (dol_off < sizeof hdr || fst_off < sizeof hdr) {
        danada(c, 0, "la cabecera apunta dentro de sí misma (DOL 0x%X, FST 0x%X)", dol_off, fst_off);
        goto fin;
    }
#endif
    /* el DOL: su tamaño es el fin de la sección más alta (7 de texto + 11 de datos), como boot.c */
    if (leer_justo(fs, fd, dol_off, dh, sizeof dh, &err) != 0) {
        danada(c, err, "la cabecera del DOL (0x%X, %u bytes) no se lee", dol_off, (unsigned)sizeof dh);
        goto fin;
    }
#if ISO_MUTANTE == 8 /* mutante: solo las secciones de texto */
    for (i = 0; i < 7; i++) {
#else
    for (i = 0; i < 18; i++) {
#endif
        uint64_t o = be32(dh + 4 * i), s = be32(dh + 0x90 + 4 * i);
        if (s && o + s > dol_len) dol_len = o + s;
    }
    if (dol_len > ISO_DOL_MAX || dol_off + dol_len > c->tam) {
        danada(c, 0, "el DOL (0x%X, %u bytes) no cabe en el fichero", dol_off, (unsigned)dol_len);
        goto fin;
    }
    dol = (uint8_t*)malloc((size_t)dol_len);
    if (dol == NULL || leer_justo(fs, fd, dol_off, dol, (uint32_t)dol_len, &err) != 0) {
        danada(c, err, dol ? "el DOL (0x%X, %u bytes) no se lee" : "sin memoria para el DOL (0x%X, %u bytes)", dol_off, (unsigned)dol_len);
        goto fin;
    }
    sha1_hex(dol, (size_t)dol_len, c->sha1);
    if (strcmp(c->sha1, sha1) != 0) {
#if ISO_MUTANTE == 6 /* mutante: otro sha1 = «dañada» */
        danada(c, 0, "sha1 %u%u", 0, 0);
#else
        c->estado = ISO_C_VERSION;
        snprintf(c->motivo, sizeof c->motivo, "sha1 del DOL distinto");
#endif
        goto fin;
    }
    /* el FST mínimo: cabe, y ningún fichero pasa del final */
#if ISO_MUTANTE != 2 /* mutante: sin la comprobación del FST (la ISO truncada pasa) */
    if (fst_size < 12 || fst_size > ISO_FST_MAX || (uint64_t)fst_off + fst_size > c->tam) {
        danada(c, 0, "el FST (0x%X, %u bytes) no cabe en el fichero", fst_off, fst_size);
        goto fin;
    }
    fst = (uint8_t*)malloc(fst_size);
    if (fst == NULL || leer_justo(fs, fd, fst_off, fst, fst_size, &err) != 0) {
        danada(c, err, "el FST (0x%X, %u bytes) no se lee", fst_off, fst_size);
        goto fin;
    }
    n_ent = be32(fst + 8);
    if (n_ent == 0 || n_ent > fst_size / 12) {
        danada(c, 0, "el FST dice %u entradas en %u bytes", n_ent, fst_size);
        goto fin;
    }
    for (i = 1; i < n_ent; i++) {
        const uint8_t* e = fst + 12 * i;
        if (e[0] == 0 && (uint64_t)be32(e + 4) + be32(e + 8) > c->tam) {
            danada(c, 0, "el fichero %u del FST acaba en 0x%X, pasado el final", i, be32(e + 4) + be32(e + 8));
            goto fin;
        }
    }
#endif
#if ISO_MUTANTE == 2
    (void)fst_off, (void)fst_size, (void)n_ent;
#endif
    c->estado = ISO_C_BUENA;
fin:
    free(dol);
    free(fst);
    fs->cerrar(fs->ud, fd);
}

typedef struct Lista {
    char (*nombres)[ISO_RUTA_MAX];
    int n, max, vistos; /* vistos: todos los .iso/.gcm (aunque no quepan en la lista) */
} Lista;
static void lista_cb(void* p, const char* nombre, int es_dir) {
    Lista* l = (Lista*)p;
    if (es_dir || !iso_es_candidato(nombre)) return;
    l->vistos++;
    if (l->n >= l->max) return;
    copia(l->nombres[l->n++], ISO_RUTA_MAX, nombre);
}
static int cmp_nombre(const void* a, const void* b) { return strcmp((const char*)a, (const char*)b); }
#if ISO_MUTANTE == 7
static int cmp_reves(const void* a, const void* b) { return -cmp_nombre(a, b); }
#endif

/* «uma0:data/scon4/iso» → «uma0:» */
static void dispositivo(const char* dir, char* d, size_t n) {
    const char* p = strchr(dir, ':');
    size_t k = p ? (size_t)(p - dir) + 1 : 0;
    if (k >= n) k = 0;
    memcpy(d, dir, k);
    d[k] = 0;
}

void iso_buscar(const IsoFs* fs, const char* const* raices, int n, const char* sha1, IsoBusqueda* b) {
    static char nombres[ISO_LISTA_MAX][ISO_RUTA_MAX];
    int i, k, primera_mala = -1;
    int prueba = b->prueba;
    memset(b, 0, sizeof *b);
    b->prueba = prueba;
    b->elegida = -1;
    b->veredicto = ISO_V_NO_ENCONTRADA;
    if (n > ISO_RAICES_MAX) n = ISO_RAICES_MAX;
    for (i = 0; i < n; i++) {
        IsoRaizRes* rr = &b->raiz[b->n_raices++];
#if ISO_MUTANTE == 11 /* mutante: se corta al tope ANTES de ordenar (en el orden de la lectura de la carpeta) */
        Lista l = {nombres, 0, ISO_CAND_RAIZ, 0};
#else
        Lista l = {nombres, 0, ISO_LISTA_MAX, 0};
#endif
        copia(rr->dir, sizeof rr->dir, raices[i]);
        rr->err = fs->listar(fs->ud, raices[i], lista_cb, &l);
        if (rr->err < 0) {
            char dev[16];
            rr->clase = fs->clase(rr->err);
            dispositivo(raices[i], dev, sizeof dev);
            if (dev[0]) {
                rr->disp_err = fs->listar(fs->ud, dev, NULL, NULL);
                if (rr->disp_err < 0) rr->disp_clase = fs->clase(rr->disp_err);
                else rr->disp_err = 0;
            }
            continue;
        }
        rr->n_ficheros = l.vistos;
#if ISO_MUTANTE != 7
        qsort(nombres, (size_t)l.n, ISO_RUTA_MAX, cmp_nombre);
#else /* mutante: el orden al revés */
        qsort(nombres, (size_t)l.n, ISO_RUTA_MAX, cmp_reves);
#endif
#if ISO_MUTANTE == 10 /* mutante: el tope global de antes */
        for (k = 0; k < l.n && b->n_cand < ISO_CAND_RAIZ; k++) {
#else
        for (k = 0; k < l.n && k < ISO_CAND_RAIZ && b->n_cand < ISO_CAND_MAX; k++) {
#endif
            IsoCand* c = &b->cand[b->n_cand];
            char ruta[ISO_RUTA_MAX * 2 + 2];
            snprintf(ruta, sizeof ruta, "%.*s/%.*s", ISO_RUTA_MAX - 1, raices[i], ISO_RUTA_MAX - 1, nombres[k]);
            iso_comprobar(fs, ruta, sha1, c);
            b->n_cand++;
            if (c->estado == ISO_C_BUENA) {
                b->elegida = b->n_cand - 1;
                b->veredicto = ISO_V_ENCONTRADA;
                return;
            }
            if ((c->estado == ISO_C_VERSION || c->estado == ISO_C_DANADA) && primera_mala < 0) {
                primera_mala = b->n_cand - 1;
#if ISO_MUTANTE == 5 /* mutante: se para en la primera con el ID bueno aunque sea mala */
                b->elegida = primera_mala;
                b->veredicto = c->estado == ISO_C_VERSION ? ISO_V_VERSION : ISO_V_DANADA;
                return;
#endif
            }
        }
    }
    if (primera_mala >= 0) {
        b->elegida = primera_mala;
        b->veredicto = b->cand[primera_mala].estado == ISO_C_VERSION ? ISO_V_VERSION : ISO_V_DANADA;
    }
}

int iso_carpeta(const IsoFs* fs, const char* ruta) {
    char p[ISO_RUTA_MAX];
    const char* dos = strchr(ruta, ':');
    size_t i = dos ? (size_t)(dos - ruta) + 1 : 0, k = strlen(ruta);
    int err = 0;
    if (k >= sizeof p) return -1;
    if (ruta[i] == '/') i++;
    for (; i <= k; i++) {
        if (ruta[i] != '/' && ruta[i] != 0) continue;
        memcpy(p, ruta, i);
        p[i] = 0;
        err = fs->mkdir(fs->ud, p);
#if ISO_MUTANTE == 4 /* mutante: sin la lección del EACCES (solo vale un mkdir que va bien) */
        if (err != 0 && fs->clase(err) != ISO_E_OTRO) return err;
#else
        if (err != 0 && !fs->es_dir(fs->ud, p)) return err;
#endif
        err = 0;
    }
    return err;
}

int iso_idioma(int lang_sce, int forzado) {
    if (forzado == ISO_ES || forzado == ISO_EN) return forzado;
#if ISO_MUTANTE == 9 /* mutante: el francés (2) por el español */
    return lang_sce == 2 ? ISO_ES : ISO_EN;
#else
    return lang_sce == 3 ? ISO_ES : ISO_EN; /* SCE_SYSTEM_PARAM_LANG_SPANISH */
#endif
}

static const char* const TXT[2][T_N_TEXTOS] = {
    {
        "SCON4 para PS Vita",
        "ISO de SCON4 2.1.0 encontrada",
        "No encuentro la ISO de SCON4",
        "La ISO no es SCON4 2.1.0",
        "La ISO de SCON4 está dañada o incompleta",
        "Ruta",
        "Versión",
        "SCON4 2.1.0 (ID SG4JDA; sha1 del DOL correcto)",
        "Memoria libre al arrancar",
        "Pulsa START para salir",
        "Dónde he buscado (por orden):",
        "Copia la ISO de SCON4 2.1.0 (ID SG4JDA, 1 459 978 240 bytes) a:",
        "  ux0:data/scon4/iso/   (cualquier nombre acabado en .iso)",
        "Ignoradas (otro juego):",
        "sha1 del DOL leído",
        "sha1 que espero (2.1.0)",
        "Esta versión de la app todavía no arranca el juego: solo comprueba la ISO.",
        "MODO DE PRUEBA (pruebas/modo_prueba.txt): solo pruebas/",
        "sin .iso/.gcm",
        "%d fichero(s) .iso/.gcm",
        "no existe la carpeta",
        "sin permiso (app safe)",
        "no montado",
        "error 0x%08X",
        "se lee, pero falta la carpeta",
        "se lee",
        "con data/scon4/iso",
        "sin data/scon4/iso",
        "No se pueden leer:",
        "no se lee",
        "Hace falta SCON4 2.1.0: parchea la ISO original con el parche oficial 2.1.0 y cópiala otra vez.",  /* RKO (17/12/26 18:26) — sin la web de SCON4 (lo pidió su equipo) */
        "Vuelve a copiar la ISO entera (el tamaño correcto es 1 459 978 240 bytes).",
        "Motivo",
    },
    {
        "SCON4 for PS Vita",
        "SCON4 2.1.0 ISO found",
        "SCON4 ISO not found",
        "The ISO is not SCON4 2.1.0",
        "The SCON4 ISO is damaged or incomplete",
        "Path",
        "Version",
        "SCON4 2.1.0 (ID SG4JDA; DOL sha1 matches)",
        "Free memory at startup",
        "Press START to exit",
        "Where I looked (in order):",
        "Copy the SCON4 2.1.0 ISO (ID SG4JDA, 1,459,978,240 bytes) to:",
        "  ux0:data/scon4/iso/   (any name ending in .iso)",
        "Ignored (another game):",
        "DOL sha1 read",
        "Expected sha1 (2.1.0)",
        "This version of the app does not start the game yet: it only checks the ISO.",
        "TEST MODE (pruebas/modo_prueba.txt): only pruebas/",
        "no .iso/.gcm",
        "%d .iso/.gcm file(s)",
        "folder does not exist",
        "no permission (safe app)",
        "not mounted",
        "error 0x%08X",
        "readable, but no folder",
        "readable",
        "with data/scon4/iso",
        "no data/scon4/iso",
        "Cannot be read:",
        "unreadable",
        "SCON4 2.1.0 is required: patch the original ISO with the official 2.1.0 patch and copy it again.",
        "Copy the whole ISO again (the right size is 1,459,978,240 bytes).",
        "Reason",
    },
};

const char* iso_txt(int idioma, int clave) {
    if (idioma != ISO_EN) idioma = ISO_ES;
    return clave >= 0 && clave < T_N_TEXTOS ? TXT[idioma][clave] : "";
}

void iso_raiz_txt(int idioma, const IsoRaizRes* r, char* buf, size_t n) {
    char e[96];
    if (r->err == 0) {
        if (r->n_ficheros == 0) snprintf(e, sizeof e, "%s", iso_txt(idioma, T_R_VACIA));
        else snprintf(e, sizeof e, iso_txt(idioma, T_R_FICHEROS), r->n_ficheros);
    } else {
        /* el dispositivo manda: si no se lee, eso es lo que hay que decir */
        int cl = r->disp_err < 0 ? r->disp_clase : r->clase, er = r->disp_err < 0 ? r->disp_err : r->err;
        if (r->disp_err == 0 && r->clase == ISO_E_NOEXISTE && strchr(r->dir, ':') && strncmp(r->dir, "ux0:", 4) != 0)
            snprintf(e, sizeof e, "%s", iso_txt(idioma, T_D_NOEXISTE_CARPETA));
        else if (cl == ISO_E_NOEXISTE) snprintf(e, sizeof e, "%s", iso_txt(idioma, T_R_NOEXISTE));
        else if (cl == ISO_E_PERMISO) snprintf(e, sizeof e, "%s (0x%08X)", iso_txt(idioma, T_R_PERMISO), (unsigned)er);
        else if (cl == ISO_E_NODISP) snprintf(e, sizeof e, "%s (0x%08X)", iso_txt(idioma, T_R_NODISP), (unsigned)er);
        else snprintf(e, sizeof e, iso_txt(idioma, T_R_ERROR), (unsigned)er);
    }
    snprintf(buf, n, "%s/: %s", r->dir, e);
}

void iso_cand_txt(int idioma, const IsoCand* c, char* buf, size_t n) {
#if ISO_MUTANTE != 13 /* mutante: la que no se lee, como «otro juego» */
    if (c->estado == ISO_C_NO_LEE) {
        snprintf(buf, n, "%s (%s, 0x%08X)", c->ruta, iso_txt(idioma, T_NO_LEE), (unsigned)c->err);
        return;
    }
#else
    (void)idioma;
#endif
    snprintf(buf, n, "%s (ID %s)", c->ruta, c->id[0] ? c->id : "-");
}

int iso_sondear(const IsoFs* fs, const char* base, IsoSondeo s[2]) {
    static const char* const DEV[2] = {"uma0:", "imc0:"};
    int i;
    if (strncmp(base, "ux0:", 4) != 0) return 0;
    for (i = 0; i < 2; i++) {
        char d[ISO_RUTA_MAX];
        memset(&s[i], 0, sizeof s[i]);
        copia(s[i].disp, sizeof s[i].disp, DEV[i]);
        s[i].err_disp = fs->listar(fs->ud, DEV[i], NULL, NULL);
        if (s[i].err_disp > 0) s[i].err_disp = 0;
        s[i].clase_disp = s[i].err_disp < 0 ? fs->clase(s[i].err_disp) : 0;
        snprintf(d, sizeof d, "%s%s/iso", DEV[i], base + 4);
        s[i].err_dir = fs->listar(fs->ud, d, NULL, NULL);
        if (s[i].err_dir > 0) s[i].err_dir = 0;
        s[i].clase_dir = s[i].err_dir < 0 ? fs->clase(s[i].err_dir) : 0;
    }
    return 2;
}

void iso_sondeo_txt(int idioma, const IsoSondeo* s, char* buf, size_t n) {
    if (s->err_disp == 0)
        snprintf(buf, n, "%s %s (%s)", s->disp, iso_txt(idioma, T_S_LEE), iso_txt(idioma, s->err_dir == 0 ? T_S_CARPETA : T_S_SIN_CARPETA));
    else if (s->clase_disp == ISO_E_OTRO) {
        char e[40];
        snprintf(e, sizeof e, iso_txt(idioma, T_R_ERROR), (unsigned)s->err_disp);
        snprintf(buf, n, "%s %s", s->disp, e);
    } else
        snprintf(buf, n, "%s %s (0x%08X)", s->disp,
                 iso_txt(idioma, s->clase_disp == ISO_E_PERMISO ? T_R_PERMISO : s->clase_disp == ISO_E_NODISP ? T_R_NODISP : T_R_NOEXISTE),
                 (unsigned)s->err_disp);
}

const char* iso_veredicto_nombre(int v) {
    return v == ISO_V_ENCONTRADA ? "ENCONTRADA" : v == ISO_V_NO_ENCONTRADA ? "NO_ENCONTRADA" : v == ISO_V_VERSION ? "VERSION_EQUIVOCADA" : "DANADA";
}
const char* iso_estado_nombre(int e) {
    return e == ISO_C_BUENA ? "buena" : e == ISO_C_OTRA_ID ? "otra-id" : e == ISO_C_VERSION ? "version" : e == ISO_C_DANADA ? "danada" : "no-lee";
}

void iso_informe(const IsoBusqueda* b, char* buf, size_t n) {
    size_t u = 0;
    int i;
#define PON(...) (u += (u < n ? (size_t)snprintf(buf + u, n - u, __VA_ARGS__) : 0))
    buf[0] = 0;
    PON("busqueda: %s%s, %d raices, %d candidatos, %.1f ms\n", iso_veredicto_nombre(b->veredicto), b->prueba ? " (MODO DE PRUEBA)" : "", b->n_raices, b->n_cand,
        (double)b->us / 1000.0);
    for (i = 0; i < b->n_raices; i++) {
        char l[ISO_RUTA_MAX + 128];
        iso_raiz_txt(ISO_ES, &b->raiz[i], l, sizeof l);
        PON("raiz %d: %s (err 0x%08X, dispositivo 0x%08X)\n", i + 1, l, (unsigned)b->raiz[i].err, (unsigned)b->raiz[i].disp_err);
    }
    for (i = 0; i < b->n_cand; i++) {
        const IsoCand* c = &b->cand[i];
        PON("cand %d: %s id=%s tam=%llu estado=%s sha1=%s%s%s (err 0x%08X)%s\n", i + 1, c->ruta, c->id, (unsigned long long)c->tam, iso_estado_nombre(c->estado),
            c->sha1[0] ? c->sha1 : "-", c->motivo[0] ? " motivo: " : "", c->motivo, (unsigned)c->err, i == b->elegida ? " <- ELEGIDA" : "");
    }
#undef PON
    if (u >= n && n > 4) memcpy(buf + n - 4, "...", 4);
}
