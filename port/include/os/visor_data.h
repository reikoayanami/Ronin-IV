/* RKO (24/10/26 20:59) — T7.11: la lectura del estado de los luchadores para el visor y para la frame data (ADR 006 punto 15; docs/f7/mando.md
 * §4.1-§4.2). CONTRATO del orquestador, escrito antes de repartir el tramo: no cambiar la API sin avisar en build/t711/AVISOS.md.
 *
 * Regla (mando.md §4.2): la lectura va separada de la salida, para que el TSV de SCON4_FRAMEDATA, el visor 2D y la frame data en
 * vivo no puedan divergir. visor_leer() hace lo que hoy hace framedata.c al leer (mismas direcciones, mismas comprobaciones de
 * puntero, misma geometría con floats del PC y en el mismo orden de operaciones) y deja los valores en bruto en un VisorFrame;
 * framedata.c pasa a ser solo el formateo del TSV, que tiene que salir IGUAL BYTE A BYTE que antes.
 * SOLO LECTURA: no escribe en la RAM de consola ni llama a nada del juego (el hash de SCON4_PAD_LOG, columnas 6 y 7 con
 * SCON4_PAD_HEAP=1, sale igual con y sin visor). C99, en libscon4_os. Se llama una vez por frame lógico en el gancho del mando
 * (HSD_PadRenewMasterStatus): el estado es el que dejó la lógica del frame N-1, que es el frame que se pone en VisorFrame.frame.
 *
 * Los campos de VisorLuchador se llaman como las columnas del TSV (tools/framedata/README.md) y guardan lo que hoy se escribe en
 * ellas, sin formatear: los temporizadores en unidades de 1/256 de frame tal cual (-1 = sin temporizador), las banderas enteras. */
#ifndef PORT_OS_VISOR_DATA_H
#define PORT_OS_VISOR_DATA_H

#include <stdint.h>

#define VISOR_NSLOT 12      /* GameCfg.chr[0..11] */
#define VISOR_MAX_CAJAS 64  /* n ≤ 0x40 en los nodos c+0x168 y c+0x16C (framedata.c) */

typedef struct VisorCaja {   /* caja de golpe ocupada (bits 0-1 de +0x0 a 0) del nodo c+0x168 */
    int32_t i;               /* índice en la tabla del nodo */
    uint32_t flags;          /* +0x0 */
    int32_t hueso;           /* +0x8 */
    float radio;             /* +0x2C (< 0 = caja de distancia) */
    float p0[3], p1[3];      /* +0x20 (frame anterior) y +0x30 (actual), por la matriz +0x4 si es válida (si no, tal cual) */
} VisorCaja;

typedef struct VisorEsfera { /* esfera de recepción activa del nodo c+0x16C */
    int32_t i;
    uint32_t flags;          /* +0x0: bit 0x10000 = radio escalado por la matriz (no se aplica), bit 8 = cápsula */
    int32_t hueso;
    float radio;
    uint8_t capsula;         /* flags & 8 y no es el caso «traslación de la matriz» (como framedata.c: entonces c1 vale) */
    float c0[3], c1[3];      /* centro (o extremos de la cápsula), ya en mundo como en el TSV */
} VisorEsfera;

typedef struct VisorLuchador {
    int hueco;               /* 0-11 */
    uint32_t chr;            /* dirección del ChrP en la consola */
    int32_t pj;              /* +0x1C */
    char nombre[9];          /* nombre corto (FD_NAMES), "?" si no se puede leer; como lo escribe el TSV */
    int32_t cpu, vida, vmax, ult_dano, guardia, gmax, chakra;
    int32_t pedida, curso, defecto, mov;
    int32_t fa;              /* +0x258 en 1/256 de frame */
    int32_t vel;             /* +0x238 */
    float anim;              /* (+0x114)+0xC × 60 (0 si no hay MotPlayer) */
    float x, y, z, suelo;
    int32_t ang;
    uint32_t ent, ent_nueva; /* +0x3BC & 0xFFFF y +0x3C0 >> 16: la entrada interpretada (historial de entrada) */
    uint32_t f0, f128, f12c, f130, f138, f140, f148, f87c;
    uint32_t libre;          /* bit 28 de +0x12C */
    int32_t g_espera, g_dur, g_fin; /* +0x2B0, +0x2AC, +0x2B4 en 1/256 de frame (-1 = sin temporizador) */
    uint32_t g_activo, g_nuevo;
    int32_t g_num, g_dano, g_aturd, g_guardia, g_ang, g_dir;
    uint32_t n_recib;
    int32_t golpe_recib;
    int32_t hitstun, blockstun, suelo_espera;
    uint32_t guard12c, guard87c;
    int cajas_nodo;          /* 0 = nodo c+0x168 no válido (el TSV escribe «-») */
    int n_cajas;
    VisorCaja cajas[VISOR_MAX_CAJAS];
    int esferas_nodo;        /* 0 = nodo c+0x16C no válido («-» sin «/n») */
    int n_esferas, esferas_off; /* activas y desactivadas (el «/n» del TSV) */
    VisorEsfera esferas[VISOR_MAX_CAJAS];
} VisorLuchador;

typedef struct VisorFrame {
    uint32_t frame;          /* frame lógico (GameState+0x34) − 1 */
    int32_t escena;          /* GameState+0x44 (6 = combate, 7 = misión) */
    int n;                   /* luchadores válidos (en el orden de los huecos) */
    VisorLuchador l[VISOR_NSLOT];
} VisorFrame;

/* Rellena f con el estado actual. Devuelve n (> 0) si hay combate (escena 6 o 7) y algún luchador válido; 0 si no (f->n = 0,
 * frame y escena rellenos igualmente). Nunca aborta: todo puntero se comprueba contra la RAM de consola antes de seguirlo. */
int visor_leer(VisorFrame* f);

/* RKO (13/11/26 19:08) — T7.23 (A): la EXTENSIÓN del visor (proyectiles y agarres), aparte de VisorFrame, que NO cambia (sus tamaños están en
 * estado_host y el TSV de SCON4_FRAMEDATA sale de él byte a byte). Contrato acordado entre A y B en build/t723/AVISOS.md (11:14).
 * Misma regla que visor_leer: SOLO LECTURA (cada puntero comprobado contra MEM1), una lectura para todos (visor sobre la imagen,
 * visor 2D, TSV aparte SCON4_FRAMEDATA_EXTRA).
 *
 * PROYECTILES (A; borrador en build/t723/a/borrador.md). Viven en 5 listas de 0xC B en lbl_80243578 (get_projectiles(i), eft_proj.c;
 * +8 primer nodo; nodo: +0 objeto, 1 = centinela, +8 siguiente): las 4 de los equipos y la 4 (spawn_projectile con e = 1). Cada
 * objeto es un bloque de 0x204 B de un pool por equipo (create_projectile) que spawn_projectile engancha delante de su lista con el
 * nodo en +0xA8. Lo que leemos de él (los usa update_projectile / fn_8005F1E0 / fn_8005F910, code_8005d4c8.c, una vez por frame
 * desde fn_80054AE4, chr_upd.c):
 *   +0x00 flags del golpe (0x40/0x80/0x100: qué guardias atraviesa, 0x1000 golpea en guardia)   +0x10 flags de estado (0x20 golpea
 *   a personajes, 0x8000 ya no golpea, 0x100/0x40 escenario)   +0x18 interruptor del golpe (-1 = apagado; fn_80109278)   +0x20 daño
 *   +0x28 aturdimiento (0 = no golpea)   +0x2C número de golpe (el que anota el rival en su anillo +0x8D0: «golpe_recib» del TSV)
 *   +0x58 nodo de cajas (el mismo formato que los nodos c+0x168/c+0x16C de los luchadores: +0x34 cuántas, +0x3C tabla de 0x40 B)
 *   +0x60 dueño (ChrP)   +0x9C flags del proyectil (0x20000: golpe a ras de suelo)   +0xB8 estado de su máquina   +0xC4 tipo (s16)
 *   +0xCC puerto del dueño (u8; c+0x4)   +0xD0 número de serie   +0x100 posición.
 * Las cajas: la 1 es la de CHOQUE entre proyectiles (fn_8005D39C solo usa esa); la 0 y de la 2 en adelante golpean a los personajes
 * (fn_8005F1E0 se salta la 1). La geometría es la del dibujo de depuración del juego (fn_800676DC, la TOUCH) y de las pruebas de choque
 * (fn_8006AC80 esfera, fn_80069D00 cápsula): ver vd_proyectiles en visor_data.c. */
#define VISOR_MAX_PROY 128      /* proyectiles por frame (los que no caben se cuentan en proy_fuera; Tenten, 403 con guardia, llega a más de 32) */
#define VISOR_MAX_CAJAS_PROY 8  /* cajas por proyectil (las que no caben, en cajas_fuera) */

enum { VISOR_EXTRA_PROY = 1, VISOR_EXTRA_AGARRE = 2 };

typedef struct VisorProyCaja {
    int32_t i;               /* índice en la tabla del nodo +0x58 */
    uint32_t flags;          /* +0x0 (forma: 4 esfera, 8 cápsula, 0x10/0x20 caja, 0x200 segmento entre matrices) */
    int32_t hueso;           /* +0x8 */
    float radio;             /* +0x2C; con el bit 0x10000, ya escalado por la matriz (|M·(r,0,0)|, como el juego) */
    uint8_t capsula;         /* 1 = cápsula p0 → p1; 0 = esfera en p0 (p1 = p0) */
    uint8_t choque;          /* 1 = la caja 1 (choque entre proyectiles: no golpea a personajes) */
    float p0[3], p1[3];      /* en mundo */
} VisorProyCaja;

typedef struct VisorProy {
    uint32_t obj;            /* dirección del proyectil en la consola */
    int lista;               /* 0-4 (get_projectiles) */
    uint32_t dueno;          /* +0x60 (ChrP) */
    int dueno_hueco;         /* hueco (0-11) del dueño en el VisorFrame del mismo instante; -1 si no está */
    int32_t tipo;            /* +0xC4 (s16) */
    uint32_t serie;          /* +0xD0 */
    int32_t estado;          /* +0xB8 */
    uint32_t f0, f10, f9c;   /* +0x0, +0x10, +0x9C */
    int32_t interruptor;     /* +0x18 (-1 = golpe apagado) */
    int32_t dano, aturd;     /* +0x20, +0x28 */
    uint32_t num;            /* +0x2C */
    uint8_t golpea;          /* puede golpear a un personaje este frame: +0x10 con 0x20 y sin 0x8000, +0x18 ≠ -1, +0x28 ≠ 0 (fn_8005F910) */
    uint8_t touch;           /* lo pinta en rojo la TOUCH del juego (fn_8010D7BC: +0x28 ≠ 0 y +0x18 ≠ -1) */
    float pos[3];            /* +0x100 */
    int cajas_nodo;          /* 0 = sin nodo de cajas válido (+0x58) */
    int n_cajas, cajas_fuera;
    VisorProyCaja cajas[VISOR_MAX_CAJAS_PROY];
} VisorProy;

/* RKO (13/11/26 19:12) — T7.23 (B): AGARRES (borrador en build/t723/b/borrador.md). No los deciden cajas (ni las de radio < 0 ni
 * throw_check, que solo aplica lo ya decidido): cada frame, chr_update (chr_upd.c) llama a throw_logic(a, b) (code_80063284.c) por cada
 * pareja de equipos distintos, e is_throw_connected(a, b) conecta el agarre que a tiene PEDIDO (+0x7FC flags, +0x800 acción − 0xA0,
 * +0x804 rango; los pone fn_8005FE04 al completar la cadena de entrada —p. ej. Y nueva— de una entrada de la tabla +0x54C) si:
 *   - DISTANCIA: get_distance_between_players(a, b) (scene_draw.c) ≤ +0x804 + fn_80063D10() (= 0): la menor distancia en el plano XZ
 *     del hueso 6 de a al hueso 6 o al hueso 3 de b (JObj de los huecos del modelo +0x110 → +0x3C, 0xB4 B; traslación +0x50/+0x60/+0x70).
 *     El rango es k · f de la entrada (k = lbl_80278E08 = 0,1): ino y naruto, 11,2 en el suelo (5Y = 400 y de espaldas 401), 15 en el aire;
 *   - ÁNGULO: fn_8004189C(a, b, 0) (chr_phys.c) = atan2 de (a − b) (posiciones +0x19C) − orientación +0x1B0, en ±0xE38 (±20°): b delante;
 *   - ESTADOS: a libre y en el suelo (+0x12C 0x4000; sin 0xA0000000 ni 0x01040000 en +0x128, +0x2EC ≤ 0…); b agarrable (no en el aire
 *     para los de suelo, ni atacando antes de que se apague su golpe —+0x2B4 ≤ 0—, ni con +0x2F0, +0x854 & 0x20 o ya agarrado) y del
 *     tipo que pide la entrada (0x200: b de pie, +0x128 & 1; 0x400: b con 0x30; 0x800: b en el aire, +0x12C & 0x40000).
 * Si los dos se agarran en el mismo frame con el mismo resultado, se anulan los dos (throw_logic). VisorAgarre trae, por luchador, la
 * geometría con la que el juego lo mide y la PREDICCIÓN: qué haría is_throw_connected si el luchador pidiera ahora su agarre (la
 * entrada de la tabla que elegiría fn_8005FE04). Solo lectura, como todo visor_data. */
#define VISOR_AGARRE_ENTRADAS 6 /* entradas de agarre (0x80 suelo, 0x100 aire) de la tabla +0x54C que se guardan */
#define VISOR_AGARRE_ANG 0xE38  /* ±20° (0x10000 por vuelta): is_throw_connected */

/* por qué no conectaría (VisorAgarre.motivo); 0 = conecta */
enum {
    VISOR_AG_CONECTA = 0,
    VISOR_AG_SIN_RIVAL,      /* ningún rival de otro equipo con modelo */
    VISOR_AG_SIN_ENTRADA,    /* la tabla no tiene un agarre que valga en este estado (p. ej. en el aire sin agarre aéreo) */
    VISOR_AG_NO_PUEDE,       /* el propio luchador no puede agarrar ahora (atacando, recibiendo, agarrando, +0x2EC…) */
    VISOR_AG_LEJOS,          /* distancia > rango */
    VISOR_AG_ANGULO,         /* el rival no está en los ±20° de delante */
    VISOR_AG_NO_AGARRABLE,   /* el rival no se puede agarrar ahora (atacando, invulnerable a agarres, agarrado…) */
    VISOR_AG_TIPO            /* el rival no está en el estado que pide la entrada (de pie / agachado / en el aire) */
};

typedef struct VisorAgarreEntrada {
    uint32_t flags;          /* +0x0 de la entrada (0x80 suelo, 0x100 aire; 0x200/0x400/0x800 tipo de rival; 0x1000 de frente,
                                0x2000 de espaldas; 0x4000 animación de fallo) */
    int32_t accion;          /* +0x4 + 0xA0 (la acción del agarre, p. ej. 400 = 5Y) */
    float rango;             /* k · +0xC */
} VisorAgarreEntrada;

typedef struct VisorAgarre {
    int hueco;               /* 0-11 */
    uint32_t chr;
    int rival_hueco;         /* el rival medido (-1 = ninguno): su objetivo +0x40 si es de otro equipo; si no, el más cercano */
    float centro[3];         /* hueso 6 de a (desde ahí mide el juego; y = la del hueso) */
    float rival_p6[3], rival_p3[3]; /* huesos 6 y 3 del rival */
    float suelo;             /* +0x174 (para dibujar el rango a ras de suelo) */
    int32_t orient;          /* +0x1B0 (0x10000 por vuelta): «delante» es la dirección (−sen, +cos) en (x, z) */
    float dist;              /* get_distance_between_players(a, rival) */
    int32_t ang;             /* fn_8004189C(a, rival, 0) (s16; con un atan2 del visor, no el del juego: ±1 unidad) */
    int n_entradas;          /* agarres de la tabla +0x54C (los que caben) */
    VisorAgarreEntrada e[VISOR_AGARRE_ENTRADAS];
    float rango_suelo, rango_aire; /* el mayor de las entradas de suelo / de aire (0 = ninguna) */
    int elegida;             /* índice en e[] de la entrada que saldría ahora (-1 = ninguna) */
    float rango;             /* su rango (0 si ninguna) */
    int8_t conecta;          /* predicción de is_throw_connected con ella: 1 conecta, -1 falla, 0 no lo intenta */
    uint8_t motivo;          /* VISOR_AG_* */
    uint8_t en_rango;        /* dist ≤ rango (o rango_suelo sin entrada elegida) y |ang| ≤ 0xE38: solo la geometría */
    uint8_t agarrable;       /* este luchador, como rival, se puede agarrar ahora (lado b, sin el tipo) */
    uint8_t pedido;          /* el juego tiene un agarre pedido: +0x7FC ≠ 0 y +0x800 ≥ 0 */
    uint8_t agarrando, agarrado; /* +0x128: 0x40000000 / 0x00100000 */
    uint32_t f7fc;           /* +0x7FC */
    int32_t pedido_accion;   /* +0x800 + 0xA0 (sin pedir, -1) */
    float pedido_rango;      /* +0x804 */
} VisorAgarre;

typedef struct VisorExtra {
    uint32_t frame;          /* el de f (VisorFrame.frame) */
    unsigned que;            /* lo que se leyó (VISOR_EXTRA_*) */
    int n_proy, proy_fuera;
    VisorProy proy[VISOR_MAX_PROY];
    /* B: */
    int n_agarre;
    VisorAgarre agarre[VISOR_NSLOT];
} VisorExtra;

/* Rellena x con lo pedido en `que` (VISOR_EXTRA_*); lo no pedido queda a cero. f = el VisorFrame leído en el mismo instante (para
 * casar dueños con huecos; puede ser NULL: entonces dueno_hueco = -1). Devuelve n_proy + n_agarre. Fuera de combate (escena ≠ 6, 7),
 * nada. Nunca aborta. */
int visor_leer_extra(VisorExtra* x, const VisorFrame* f, unsigned que);

#endif
