/* RKO (10/12/26 13:54) — T9.17 (A): la búsqueda de la ISO de SCON4 para la app de la Vita (scon4, SCON40000). C PORTABLE (se prueba en el PC con ctest:
 * port/tests/test_iso_buscar.c); la E/S va por una tabla de funciones (IsoFs): sceIo* en la Vita y POSIX en el PC (iso_fs.c).
 *
 * QUÉ HACE
 * - Raíces en orden (iso_raices): ux0:data/scon4/iso/ → ux0:data/scon4/ (sus *.iso) → uma0:data/scon4/iso/ → imc0:data/scon4/iso/. En MODO DE PRUEBA (solo si
 *   existe <base>/pruebas/modo_prueba.txt): <base>/pruebas/iso/ → <base>/pruebas/ (las de verdad NO se miran).
 * - En cada raíz, los ficheros .iso/.gcm (mayúsculas o minúsculas) ordenados por nombre (strcmp: el orden de sceIoDread no está garantizado).
 * - Cada candidato (iso_comprobar): los 6 bytes del ID (solo SG4JDA; otro ID = ignorado), el DOL por la cabecera (0x420; su tamaño = fin de la sección más alta,
 *   como boot.c) y su sha1 contra el esperado (SCON4 2.1.0: ISO_SHA1_210, el de dolload.c y config/SG4JDA/config.yml), y el FST mínimo: cabe en el fichero y
 *   ningún fichero suyo pasa del final (una ISO truncada sale «dañada» sin leer 1,4 GB).
 * - Gana el PRIMER candidato bueno (y se deja de buscar). Si no hay ninguno bueno pero sí alguno con ID SG4JDA, el veredicto es el del primero de esos:
 *   versión equivocada (DOL legible, otro sha1) o dañada (cabecera/DOL/FST fuera del fichero o ilegibles).
 * - Las carpetas con la lección de T9.15 (docs/f9/tarjeta-vita.md §3.4): en la Vita mkdir de una carpeta que ya existe puede dar EACCES y no EEXIST: si mkdir
 *   falla y es_dir dice carpeta, sigue.
 * - Idioma: español si la consola está en español (SCE_SYSTEM_PARAM_LANG_SPANISH = 3); inglés en cualquier otro. */
#ifndef SCON4_VITA_ISO_BUSCAR_H
#define SCON4_VITA_ISO_BUSCAR_H
#include <stddef.h>
#include <stdint.h>
#ifdef __cplusplus
extern "C" {
#endif

#define ISO_ID "SG4JDA"
#define ISO_SHA1_210 "40bb952936c31191162d5a9d1c761d68f2f9ba05" /* el main.dol de SCON4 2.1.0 (port/src/dolload.c, config/SG4JDA/config.yml) */
#define ISO_TAM_210 1459978240ull                                 /* la ISO 2.1.0 entera (docs/f9/scon4-paquete-memoria.md): solo para el texto */
#define ISO_RUTA_MAX 256
#define ISO_RAICES_MAX 4
/* RKO (10/12/26 14:24) — T9.17 (A), e3 (R1): el tope es POR RAÍZ (ISO_CAND_RAIZ candidatos comprobados en cada una) y se ordena ANTES de cortar (hasta
 * ISO_LISTA_MAX nombres por carpeta); así 24 .iso de otros juegos en iso/ ya no esconden la buena de la raíz siguiente */
#define ISO_CAND_RAIZ 16
#define ISO_LISTA_MAX 256
#define ISO_CAND_MAX (ISO_RAICES_MAX * ISO_CAND_RAIZ)
#define ISO_DOL_MAX (16u * 1024u * 1024u)
#define ISO_FST_MAX (1u * 1024u * 1024u)

/* clase de un código de error de la plataforma (IsoFs.clase) */
enum { ISO_E_OTRO = 0, ISO_E_NOEXISTE, ISO_E_PERMISO, ISO_E_NODISP };

typedef struct IsoFs {
    void* ud;
    /* llama a cb por cada entrada de DIR (sin «.» ni «..»); 0 = bien, < 0 = el código de error crudo de la plataforma. cb NULL = solo abrir y cerrar (sondeo) */
    int (*listar)(void* ud, const char* dir, void (*cb)(void* c, const char* nombre, int es_dir), void* c);
    int (*abrir)(void* ud, const char* ruta);                                   /* ≥ 0 descriptor; < 0 error crudo */
    int64_t (*leer)(void* ud, int fd, uint64_t off, void* buf, uint32_t n);     /* bytes leídos (< n al final) o < 0 */
    int64_t (*tam)(void* ud, int fd);                                           /* tamaño o < 0 */
    void (*cerrar)(void* ud, int fd);
    int (*mkdir)(void* ud, const char* ruta);                                   /* 0 o error crudo */
    int (*es_dir)(void* ud, const char* ruta);                                  /* 1 sí, 0 no */
    int (*clase)(int err);                                                      /* ISO_E_* */
} IsoFs;

const IsoFs* iso_fs_sistema(void); /* iso_fs.c: sceIo* en la Vita, POSIX en el PC */

/* estado de un candidato */
enum { ISO_C_BUENA = 0, ISO_C_OTRA_ID, ISO_C_VERSION, ISO_C_DANADA, ISO_C_NO_LEE };
typedef struct IsoCand {
    char ruta[ISO_RUTA_MAX];
    char id[7];        /* los 6 bytes del ID (no imprimibles como «?») */
    int estado;        /* ISO_C_* */
    int err;           /* el error crudo (ISO_C_NO_LEE, o de la lectura que falló) */
    uint64_t tam;
    char sha1[41];     /* el del DOL si se pudo leer */
    char motivo[96];   /* por qué dañada / no lee (para el registro) */
} IsoCand;

typedef struct IsoRaizRes {
    char dir[ISO_RUTA_MAX];
    int err;           /* 0 = se listó; < 0 el error crudo */
    int clase;         /* ISO_E_* de err */
    int disp_err;      /* si err: el del sondeo de la raíz del dispositivo («uma0:»); 0 = el dispositivo se lee (falta la carpeta) */
    int disp_clase;
    int n_ficheros;    /* .iso/.gcm vistos */
} IsoRaizRes;

enum { ISO_V_ENCONTRADA = 0, ISO_V_NO_ENCONTRADA, ISO_V_VERSION, ISO_V_DANADA };
typedef struct IsoBusqueda {
    int n_raices;
    IsoRaizRes raiz[ISO_RAICES_MAX];
    int n_cand;
    IsoCand cand[ISO_CAND_MAX];
    int elegida;       /* índice en cand: la buena (ENCONTRADA) o la que da el veredicto (VERSION/DANADA); -1 si NO_ENCONTRADA */
    int veredicto;     /* ISO_V_* */
    int prueba;        /* 1 = modo de prueba */
    uint64_t us;       /* lo que tardó (quien llama lo rellena si quiere) */
} IsoBusqueda;

/* las raíces (sin barra final) para BASE («ux0:data/scon4»; en el PC una carpeta): normales o de prueba. Devuelve cuántas. */
int iso_raices(const char* base, int prueba, char raices[ISO_RAICES_MAX][ISO_RUTA_MAX]);
/* 1 si existe <base>/pruebas/modo_prueba.txt (y entonces *idioma = -1, o 0/1 si lleva «idioma=es|en»); 0 si no */
int iso_modo_prueba(const IsoFs* fs, const char* base, int* idioma);
/* comprueba un fichero (sha1 = el esperado, NULL = ISO_SHA1_210) */
void iso_comprobar(const IsoFs* fs, const char* ruta, const char* sha1, IsoCand* c);
/* busca en las raíces en orden */
void iso_buscar(const IsoFs* fs, const char* const* raices, int n, const char* sha1, IsoBusqueda* b);
/* mkdir -p con la lección del EACCES (desde después de «dev:»; «ux0:data» incluida). 0 = la carpeta está; si no, el error crudo del último mkdir */
int iso_carpeta(const IsoFs* fs, const char* ruta);
/* ¿es candidato por el nombre? (.iso/.gcm, sin distinguir mayúsculas) */
int iso_es_candidato(const char* nombre);

/* el idioma: 0 español, 1 inglés. lang_sce = SCE_SYSTEM_PARAM_ID_LANG; forzado ≥ 0 manda (modo de prueba) */
enum { ISO_ES = 0, ISO_EN = 1 };
int iso_idioma(int lang_sce, int forzado);
enum {
    T_TITULO = 0, T_ENCONTRADA, T_NO_ENCONTRADA, T_VERSION, T_DANADA, T_RUTA, T_VERSION_LBL, T_VERSION_210, T_MEMORIA, T_START, T_BUSQUE, T_QUE_PONER,
    T_QUE_PONER2, T_IGNORADAS, T_SHA1_LEIDO, T_SHA1_ESPERADO, T_AUN_NO, T_MODO_PRUEBA, T_R_VACIA, T_R_FICHEROS, T_R_NOEXISTE, T_R_PERMISO, T_R_NODISP,
    T_R_ERROR, T_D_NOEXISTE_CARPETA, T_S_LEE, T_S_CARPETA, T_S_SIN_CARPETA, T_NO_LEEN, T_NO_LEE, T_VERSION_AYUDA, T_DANADA_AYUDA, T_MOTIVO, T_N_TEXTOS
};
const char* iso_txt(int idioma, int clave);
/* una línea sobre la raíz (estado), en el idioma: «ux0:data/scon4/iso: 2 ficheros» */
void iso_raiz_txt(int idioma, const IsoRaizRes* r, char* buf, size_t n);
/* el informe para el registro (en español, como todos los registros): raíces, candidatos y veredicto */
void iso_informe(const IsoBusqueda* b, char* buf, size_t n);
/* RKO (10/12/26 14:09) — T9.17 (A), e2: el SONDEO informativo de uma0: e imc0: (siempre, también con la ISO ya encontrada y en modo de prueba; no cambia el
 * veredicto): ¿se abre el dispositivo? ¿y <dev>data/scon4/iso? Solo si BASE es «ux0:…» (en el PC no hay dispositivos: 0). */
typedef struct IsoSondeo {
    char disp[8];      /* «uma0:» */
    int err_disp;      /* 0 = se lee; < 0 el error crudo */
    int clase_disp;
    int err_dir;       /* el de <dev>data/scon4/iso (0 = existe) */
    int clase_dir;
} IsoSondeo;
int iso_sondear(const IsoFs* fs, const char* base, IsoSondeo s[2]);
/* RKO (10/12/26 14:24) — T9.17 (A), e3 (R3): un candidato en la lista de «no encontrada»: «ruta (ID G4NJDA)» si es de otro juego, «ruta (no se lee, 0x…)» si no se abre */
void iso_cand_txt(int idioma, const IsoCand* c, char* buf, size_t n);
/* «uma0: se lee (sin carpeta)» / «imc0: sin permiso (app safe) (0x80010001)»… en el idioma */
void iso_sondeo_txt(int idioma, const IsoSondeo* s, char* buf, size_t n);
const char* iso_veredicto_nombre(int v);
const char* iso_estado_nombre(int e);

#ifdef __cplusplus
}
#endif
#endif
