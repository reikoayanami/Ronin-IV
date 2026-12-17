/* RKO (23/10/26 18:16) — T7.6: lector de los FIFO logs de Dolphin (.dff) y su reproductor (spike dffview, ADR 006; docs/f7/imagen.md
 * §4.1). C99 puro, sin nada del host salvo stdio y malloc: el orden de bytes de cada campo se lee a mano.
 *
 * Formato (escrito desde la descripción del código de Dolphin 2609, GPL-2.0+: Source/Core/Core/FifoPlayer/FifoDataFile.{h,cpp},
 * FifoPlayer.cpp y FifoRecorder.cpp; no se copia su código). Estructuras empaquetadas, en el ORDEN DE BYTES DEL HOST QUE GRABÓ
 * (Dolphin las escribe con fwrite): la firma 0x0D01F1F0 dice cuál es (en x86-64 y ARM, little-endian).
 *   Cabecera (128 bytes): u32 firma · u32 versión · u32 versión mínima del lector · u64 desp BP · u32 n BP · u64 desp CP · u32 n CP ·
 *     u64 desp XF · u32 n XF · u64 desp regs XF · u32 n regs XF · u64 desp lista de frames · u32 n frames · u32 banderas (1 = Wii) ·
 *     u64 desp TMEM · u32 tam TMEM · u32 tam MEM1 · u32 tam MEM2 · char[8] id del juego (sin '\0' si ocupa 8) · 24 reservados.
 *     Los n de BP, CP, XF y regs de XF son cuentas de u32; Dolphin lee min(n, su tamaño): 256, 256, 4096 y 88.
 *   Frame (64 bytes, en la lista): u64 desp FIFO · u32 tam FIFO · u32 fifoStart · u32 fifoEnd (base y fin de la FIFO de la consola) ·
 *     u64 desp actualizaciones · u32 n actualizaciones · 32 reservados.
 *   Actualización de memoria (24 bytes): u32 posición en la FIFO del frame · u32 dirección · u64 desp datos · u32 tam · u8 tipo ·
 *     3 reservados.
 *   Versiones: < 2 copias del EFB rotas (aviso); TMEM desde la 4; MEM1/MEM2 desde la 5 (antes, las de serie); id del juego
 *     desde la 6. Se rechaza lo que pide un lector más nuevo (versión mínima > 6), como Dolphin.
 * Los bytes de la FIFO y los datos de las actualizaciones son de la consola (BE) y se dejan tal cual.
 *
 * Semántica (FifoRecorder/FifoPlayer de Dolphin):
 *  - Las DL van ya en línea en la FIFO grabada (el grabador no escribe el CALL_DL sino su contenido).
 *  - Una actualización se graba al analizar la orden que lee esa memoria, ANTES de añadir la orden: su posición es la del
 *    primer byte de esa orden. El reproductor entrega la FIFO hasta esa posición, copia los datos y sigue. Las que tienen
 *    posición ≥ tamaño de la FIFO no se aplican nunca (Dolphin tampoco).
 *  - Todas las actualizaciones (texturas, XF de LOAD_INDX, vértices y «TMEM», que es el origen en RAM de una carga de TLUT o
 *    de una precarga) se escriben en la RAM en (dirección & 0x01FFFFFF); el bit 28 (MEM2) solo existe en Wii.
 *  - El grabador solo apunta lo que cambia respecto a su copia, que empieza a cero: la memoria que vale 0 no se graba nunca.
 * RKO (23/10/26 18:50) — T7.6 (R): revisado contra un oráculo independiente (tools/gxfifo.py dff, escrito solo desde Dolphin):
 * mismas líneas en los 60 frames de las dos grabaciones del usuario. Dónde se separa de Dolphin, a propósito (ningún fichero
 * de Dolphin lo produce):
 *  - la versión 0 se rechaza (Dolphin la acepta, pero nunca la escribió); Wii y MEM1 ≠ 24 MiB, también (Dolphin compara MEM1
 *    con la suya y la rechaza igual);
 *  - las actualizaciones se ordenan por posición; Dolphin las aplica en el orden del fichero (exige que vengan ordenadas);
 *  - una posición que no es el principio de una orden corta ahí el trozo, y gxdec da GXDEC_ERR_CORTA (Dolphin la aplicaría antes
 *    de esa orden); frame_entero no se ve afectado.
 * Igual que Dolphin desde la revisión: la TMEM es siempre 1 MiB desde su desplazamiento (el tamaño de la cabecera no limita la
 * lectura), y una actualización que cruza el final de MEM1 se escribe recortada (cuenta en aplicadas y en fuera).
 *
 * TMEM (las paletas cargadas antes de grabar): gxdec y aurora no tienen TMEM (aurora carga las TLUT por puntero de la RAM),
 * así que la TMEM grabada no se carga tal cual. El reproductor, con con_tmem, copia la TMEM entera DETRÁS de MEM1, en la física
 * DFF_RAM_TMEM (la vista crece a DFF_RAM_TAM + DFF_TMEM_TAM), y dff_estado_fifo con DFF_ESTADO_TLUT emite una carga de TLUT
 * (BP 0x64 + 0x65) desde esa copia para cada una de las 20 regiones de TLUT por defecto del SDK (GX_TLUT0-15 de 256 entradas y
 * GX_BIGTLUT0-3 de 1024; las ranuras de gxtrad) que no esté entera a cero en la TMEM grabada; después repone el BP 0x64
 * grabado. Dolphin guarda la TLUT del campo f de BP 0x65 en TMEM + (f << 9), en BE como en la RAM, así que la paleta que ve la
 * textura es la misma. Las texturas precargadas en TMEM (GXPreLoadEntireTexture) no se reponen (ni gxdec ni aurora las
 * modelan). */
#ifndef SCON4_GFX_DFF_H
#define SCON4_GFX_DFF_H

#include <stddef.h>
#include <stdint.h>

#include "gxdec.h"

#ifdef __cplusplus
extern "C" {
#endif

#define DFF_FIRMA 0x0D01F1F0u
#define DFF_VERSION 6u          /* la última que entiende este lector (la de Dolphin 2609) */
#define DFF_TAM_CABECERA 128u
#define DFF_TAM_FRAME 64u
#define DFF_TAM_ACT 24u
#define DFF_BP_N 256u
#define DFF_CP_N 256u
#define DFF_XF_MEM_N 4096u      /* XF 0x000-0xFFF (gxdec guarda 0x000-0x67F) */
#define DFF_XF_REG_N 88u        /* XF 0x1000-0x1057 */
#define DFF_TMEM_TAM 0x100000u  /* 1 MiB */
#define DFF_RAM_TAM 0x01800000u /* MEM1 de la GameCube */
#define DFF_RAM_TMEM DFF_RAM_TAM /* física de la copia de la TMEM en el reproductor (con_tmem): fuera de MEM1 */
#define DFF_BANDERA_WII 1u
/* RKO (06/11/26 11:26) — T7.17 (B): extensión del port. Un BP 0x52 con este bit es la copia de pantalla de un frame del juego que el
 * escritor del port (dff_escritor.h, DFFW_PROLOGO) ha metido dentro del frame siguiente del fichero, convertida en copia a textura
 * con borrado. Dolphin no mira los bits 17-23 del registro (UPE_Copy de BPMemory.h acaba en el 16), así que para él es solo esa
 * copia; dffview, con --entero, corta ahí el frame de aurora como en directo (la copia de pantalla termina el frame) y aplica las
 * actualizaciones de cada trozo antes de él. */
#define DFF_BP52_PROLOGO 0x800000u

/* tipo de una actualización (MemoryUpdate::Type de Dolphin) */
enum { DFF_ACT_TEXTURA = 0x01, DFF_ACT_XF = 0x02, DFF_ACT_VERTICES = 0x04, DFF_ACT_TMEM = 0x08 };

enum {
    DFF_OK = 0,
    DFF_ERR_ES = -1,          /* no se pudo abrir o leer el fichero */
    DFF_ERR_FIRMA = -2,       /* no empieza por 0x0D01F1F0 (en ningún orden de bytes) */
    DFF_ERR_VERSION = -3,     /* versión 0 o versión mínima del lector > DFF_VERSION */
    DFF_ERR_CORTO = -4,       /* el fichero no llega a la cabecera */
    DFF_ERR_FUERA = -5,       /* un bloque (desplazamiento + tamaño) se sale del fichero */
    DFF_ERR_WII = -6,         /* grabación de Wii (bandera 1): solo hay MEM1 de GameCube */
    DFF_ERR_RAM = -7,         /* MEM1 distinta de 24 MiB (Dolphin con la RAM cambiada) */
    DFF_ERR_SIN_MEMORIA = -8, /* malloc */
    DFF_ERR_ARG = -9          /* frame inexistente o reproductor sin iniciar */
};
const char* dff_error_nombre(int rc);

typedef struct DffCabecera {
    uint32_t firma, version, version_min, banderas;
    uint64_t bp_desp, cp_desp, xf_desp, xf_reg_desp, frames_desp, tmem_desp;
    uint32_t bp_n, cp_n, xf_n, xf_reg_n, n_frames, tmem_tam;
    uint32_t mem1, mem2;      /* antes de la versión 5, las de serie (0x01800000 y 0x04000000) */
    char juego[9];            /* id del juego («SG4JDA»); vacío antes de la versión 6 */
} DffCabecera;

typedef struct DffAct {
    uint32_t pos;             /* posición en la FIFO del frame: se aplica justo antes de la orden que empieza ahí */
    uint32_t dir;             /* dirección tal como la grabó Dolphin (física de la consola) */
    uint32_t tam;
    uint8_t tipo;             /* DFF_ACT_* (otros valores se conservan tal cual) */
    const uint8_t* datos;     /* tam bytes dentro del fichero cargado */
} DffAct;

typedef struct DffFrame {
    const uint8_t* fifo;      /* los bytes de GX del frame (BE, DL en línea) */
    uint32_t fifo_tam;
    uint32_t fifo_ini, fifo_fin; /* fifoStart/fifoEnd: base y fin de la FIFO de la consola al grabar */
    uint32_t n_act;
    DffAct* act;              /* ordenadas por pos (orden estable; el grabador ya las da así) */
    uint32_t n_tarde;         /* con pos ≥ fifo_tam: no se aplican */
} DffFrame;

typedef struct Dff {
    DffCabecera cab;
    int le;                   /* 1 si el host que grabó era little-endian */
    int efb_roto;             /* versión < 2: Dolphin avisa de copias del EFB rotas */
    uint32_t desordenadas;    /* actualizaciones que no venían ordenadas por posición (0 en un fichero de Dolphin) */
    /* estado inicial, ya en valores (convertidos del orden del host); lo que el fichero no trae, a cero */
    uint32_t bp[DFF_BP_N], cp[DFF_CP_N], xf_mem[DFF_XF_MEM_N], xf_reg[DFF_XF_REG_N];
    const uint8_t* tmem;      /* bytes de TMEM tal cual; NULL antes de la versión 4 */
    uint32_t tmem_tam;        /* DFF_TMEM_TAM si hay TMEM (cab.tmem_tam no limita la lectura, como en Dolphin) */
    uint32_t n_frames;
    DffFrame* frames;
    DffAct* acts;             /* todas las actualizaciones (frames[i].act apunta aquí) */
    uint32_t n_acts;
    uint64_t bytes_fifo, bytes_act;
    uint8_t* datos;           /* el fichero entero (del Dff) */
    size_t tam;
    char error[192];          /* detalle del último error */
} Dff;

/* Abre y valida un .dff (todo el fichero a memoria). Cualquier error deja d vacío (dff_cerrar no hace falta, pero se puede
 * llamar) y el detalle en d->error. Ninguna lectura sale del fichero: cada bloque se comprueba antes de tocarlo. */
int dff_abrir(Dff* d, const char* ruta);
/* lo mismo desde un búfer (se copia: el llamador puede liberarlo) */
int dff_leer(Dff* d, const uint8_t* datos, size_t tam);
void dff_cerrar(Dff* d);

/* ---- estado inicial ---- */
/* el registro de gxdec con el estado grabado, copiado tal cual (BP con 24 bits, máscara 0xFFFFFF, XF 0x000-0x67F y 0x1000-0x1057) */
void dff_estado_regfile(const Dff* d, GxRegFile* r);

#define DFF_ESTADO_BORRAR_EFB 1u /* como ClearEfb del FifoPlayer: copia con borrado de 640×528 y repone 0x49/0x4A/0x4B/0x4D */
#define DFF_ESTADO_TLUT 2u       /* recargar las TLUT por defecto desde la copia de la TMEM (reproductor con con_tmem) */
/* Órdenes de FIFO (BE) que llevan el registro de gxdec al grabado, como LoadRegisters del FifoPlayer: un BP 0x00 de más (anula
 * una máscara 0xFE pendiente), los BP 0x00-0xFF en orden salvo los que disparan algo (dff_bp_disparador), CP 0x30, 0x40, 0x50,
 * 0x60, VAT A/B/C de los 8 formatos y base y paso de los 16 arrays, XF 0x000-0x67F en bloques que gxtrad pasa sin trocear
 * (matrices de 12, normales de 9, luces de 16, huecos de 16) y los registros de XF salvo los desconocidos (dff_xf_desconocido),
 * con viewport y proyección enteros; luego, según opciones, el borrado del EFB y las TLUT. XF 0x680-0xFFF no se emite (gxdec no
 * lo guarda y no es memoria con uso). Escribe como mucho cap bytes en out (puede ser NULL) y devuelve los que necesita.
 * Aplicadas a un gxdec recién iniciado, su registro queda igual que dff_estado_regfile salvo los BP disparadores (0x45, 0x47,
 * 0x48, 0x52, 0x63, 0x65, 0x67), los XF desconocidos y, si la máscara grabada (BP 0xFE) no es 0xFFFFFF, el BP 0xFF. */
uint32_t dff_estado_fifo(const Dff* d, unsigned opciones, uint8_t* out, uint32_t cap);
int dff_bp_disparador(unsigned reg);   /* BP que el FifoPlayer no recarga: fin de dibujo, testigos, copia, cargas, rendimiento */
int dff_xf_desconocido(unsigned dir);  /* registros de XF que no recarga: 0x1007, 0x1013-0x1017, 0x1027-0x103E, 0x1048-0x104F */
/* región de TLUT por defecto del SDK de la ranura s (0-19, como gxtrad_ranura_tlut): campo de TMEM de BP 0x65 y líneas de 32 bytes */
void dff_tlut_region(unsigned s, uint32_t* campo, uint32_t* lineas);

/* ---- reproductor ---- */
typedef struct DffRepro {
    const Dff* dff;
    uint8_t* ram;             /* DFF_RAM_TAM bytes (+ DFF_TMEM_TAM con con_tmem), a cero al empezar */
    GxMemView mem;            /* la vista que se pasa a gxdec/gxtrad */
    int con_tmem;
    uint32_t frame;           /* frame en curso; UINT32_MAX = ninguno */
    uint32_t hechos;          /* frames cuyas actualizaciones están ya todas en la RAM (los primeros) */
    uint32_t pos, sig;        /* posición en la FIFO del frame en curso y siguiente actualización */
    uint32_t aplicadas, fuera; /* acumulados: copiadas (enteras o recortadas) y no enteras en MEM1 (saltadas, recortadas, MEM2) */
    uint64_t bytes;           /* bytes copiados */
    /* RKO (23/10/26 18:51) — T7.6 (dffview): 1 = las actualizaciones de TEXTURA de cada frame se aplican al empezarlo (como las
     * «early memory updates» de Dolphin, pero solo ellas) y no parten trozos. Dolphin graba la memoria de una textura cuando
     * vacía el lote de dibujos, en la orden de estado SIGUIENTE al dibujo que la usa (título de SG4JDA, frame 0: el fondo se
     * dibuja en +2dcfc y su textura llega en +2dd48), así que aplicarla en su posición deja el dibujo con la RAM vieja (a cero
     * en el primer frame: pantalla negra). Las de vértices, XF y TLUT sí van en la orden que las lee. 0 por defecto (iniciar).
     * RKO (23/10/26 18:59) — T7.6 (R): a trozos, al saltar de frame y con frame_entero, cada frame se aplica igual (primero sus
     * texturas, luego lo demás por posición) y cada actualización cuenta una vez; en las dos grabaciones del usuario ninguna
     * textura se solapa con otra actualización del mismo frame, así que la RAM final es la misma que por posición. */
    int texturas_antes;
} DffRepro;

/* RAM a cero (con con_tmem, la TMEM grabada en DFF_RAM_TMEM) */
int dff_repro_iniciar(DffRepro* r, const Dff* d, int con_tmem);
void dff_repro_cerrar(DffRepro* r);
/* Empieza el frame f. Si no es el siguiente al último, rehace la RAM: a cero y con las actualizaciones (aplicables) de los
 * frames 0..f-1 enteras; si lo es, antes termina de aplicar las que le queden al frame en curso. */
int dff_repro_frame(DffRepro* r, uint32_t f);
/* Siguiente trozo del frame en curso: aplica a la RAM las actualizaciones de la posición actual y entrega la FIFO hasta la
 * siguiente actualización (o el final). Devuelve 1 con un trozo (len > 0) y 0 al acabar el frame. Uso:
 *     dff_repro_frame(&r, f); while (dff_repro_trozo(&r, &p, &n)) gxdec_run(&dec, p, n, vis, ud);
 * Los trozos empiezan siempre en una orden (la posición de una actualización es la de su orden), así que gxdec puede
 * recorrerlos uno a uno con el mismo GxDec (sus cuentas y su hash se acumulan). */
int dff_repro_trozo(DffRepro* r, const uint8_t** fifo, uint32_t* len);
/* Como «actualizaciones antes de tiempo» del FifoPlayer, pero por frame: empieza f, aplica de golpe todas sus actualizaciones y
 * entrega la FIFO entera (para quien lee la RAM al final del frame, como aurora). */
int dff_repro_frame_entero(DffRepro* r, uint32_t f, const uint8_t** fifo, uint32_t* len);
/* RKO (06/11/26 11:26) — T7.17 (B): en el frame en curso (dff_repro_frame), aplica las actualizaciones que quedan con posición < pos (en
 * orden) y deja ahí la posición; para reproducir de golpe un trozo [anterior, pos) de la FIFO (los frames del prólogo, ver
 * DFF_BP52_PROLOGO). */
int dff_repro_hasta(DffRepro* r, uint32_t pos);

#ifdef __cplusplus
}
#endif
#endif
