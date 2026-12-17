/* RKO (11/11/26 19:47) — T7.21a (A): las cajas de golpe y las esferas de recepción SOBRE la imagen del juego (contrato: sobre.h, API vs_*;
 * ADR 006 puntos 15, 16 y 20; docs/f7/mando.md §4.2 y §4.4).
 *
 * QUÉ HACE. Al cerrar cada copia al XFB (vs_cierre, desde iz_frame con gxtrad_frame ya hecho) toma la instantánea de la geometría
 * (visor_leer, la misma lectura que el visor 2D y que SCON4_FRAMEDATA) y la vista de la cámara del combate, y deja lista la de la
 * imagen que se cierra (la que tomó en el cierre anterior: ver abajo) con la proyección de su FIFO. Luego (vs_dibujar) proyecta
 * cada caja y cada esfera y las pinta con ImGui en la lista de fondo, recortadas al rectángulo de la imagen.
 * SOLO LEE: nada de aquí escribe en la RAM de consola, ni llama al juego, ni entra en el EFB (ImGui va en la pasada de la
 * superficie); SCON4_PAD_LOG y las capturas canónicas salen iguales con esto encendido o apagado.
 *
 * QUÉ INSTANTÁNEA VA CON QUÉ IMAGEN (medido; build/t721/a/borrador.md). El bucle del juego (GAME_Main, src/game/m_game.c) hace, en
 * cada vuelta: esperar el retrace → DIBUJAR (fn_80011884) → gancho del mando y LÓGICA → COPIAR al XFB (fn_80011804). Es decir, la
 * imagen que cierra la copia k se dibujó ANTES de la lógica de esa vuelta: enseña el estado que dejó la vuelta anterior, y la RAM
 * al cerrar la copia k va un frame lógico POR DELANTE de la imagen k (es el estado que enseñará la imagen k + 1). Con visor_leer al
 * cerrar, las cajas iban un frame adelantadas (20 px en una embestida). Por eso vs_cierre guarda DOS instantáneas: la que lee al
 * cerrar la copia k queda «pendiente» y se enseña con la imagen k + 1; la que se dibuja con la imagen k es la que se leyó al cerrar
 * la k − 1. Vale mientras haya una copia por frame lógico (en el port siempre: una entrada de mando por retrace); si entre dos
 * cierres el contador de frames lógicos no avanza 0 o 1 (la capa estuvo apagada, una carga), la pendiente se tira y esa imagen
 * sale sin cajas. Con la pausa del port (en el gancho, antes de la lógica) la imagen que queda en la ventana es la de la última
 * copia y la instantánea que se dibuja, la suya.
 * Comprobado contra la FIFO (el arnés de build/t721/a/arnes; 29 222 copias de combate de 8 ejecuciones, G4NJDA y SG4JDA, también
 * con las cámaras de las técnicas finales, por equipos y con 4 jugadores): el juego carga en XF la matriz modelo-vista de cada
 * hueso rígido, y vista · hueso de la instantánea que aquí se pinta está entre las cargadas en esa misma FIFO (error ≤ 1,5e-5) en
 * 9 de los 11 huesos de cada luchador que se ve (el 77-82 % de los leídos; los otros 2 no se cargan como hueso rígido); con la
 * RAM del propio cierre, casi ninguna (0,2-19 %: los frames quietos). Y contra las cajas que pinta el propio juego (el TOUCH de su
 * pausa de depuración, encendido en el arnés): con los luchadores quietos, el 99,2-99,8 % de nuestro contorno cae a ≤ 1,5 px de
 * su trazo; en movimiento el dibujo de depuración del juego va un frame por detrás de su propio modelo (borrador.md §5).
 *
 * LA CÁMARA (medido en build/t721/a/borrador.md):
 *  - la VISTA es la del CObj de la escena de combate: el objeto del primer GObj de clasificador 0 de las listas de p_link (lo que
 *    hace fn_8001D71C, src/game/camera.c: «CObj de la cámara de la escena»; lo crea fn_8001D750 y lo dibuja fn_80064120,
 *    src/game/scene_draw.c, con HSD_CObjSetCurrent → HSD_CObjSetupViewingMtx). Con él dibuja el juego a los luchadores, el
 *    escenario y sus propias cajas de depuración (game_display_touch_update → fn_800676DC → fn_8007C440 dentro de fn_80064120).
 *    Su matriz de vista 3×4 (mundo → cámara, la cámara mira a −z) está en +0x54. La lógica mueve la cámara y deja la matriz ya
 *    rehecha (al cerrar la copia el CObj nunca está «sucio»: 0 de 2571 copias medidas; lleva además el temblor de los golpes,
 *    que no sale de ojo/objetivo), y el dibujo siguiente la usa tal cual: la matriz leída al cerrar la copia k es la de la
 *    imagen k + 1, como la geometría, y va en la misma instantánea. Si un día estuviera sucia al cerrar (bit 0x40000000 de +0x8
 *    o el bit 2 de los WObj de ojo/objetivo), el dibujo la reharía con C_MTXLookAt: entonces se calcula aquí igual (ojo, up del
 *    roll y objetivo).
 *  - la PROYECCIÓN y el VIEWPORT son los que vio el traductor: gxtrad anota en GxTrad.persp cada pareja de proyección en
 *    perspectiva (XF 0x1020-0x1025) y viewport (XF 0x101A-0x101F) con la que hubo dibujos en el frame (al cerrar, el registro ya
 *    tiene la ortográfica del HUD). Estas sí son de la imagen que se cierra (su FIFO). De ellas se toma la que casa con la
 *    perspectiva del CObj (fov y aspecto de +0x40/+0x44) y, si ninguna casa (otra proyección puesta en el traductor, p. ej. un
 *    futuro 16:9), la de más vértices. Solo si el traductor no vio ninguna se calcula del CObj. En lo medido el traductor ve
 *    siempre UNA perspectiva por copia en combate y casa con el CObj (VsCamara.origen = 1 en las 29 037 con cámara).
 *  RKO (13/11/26 07:40) — T7.22b (C): CON LA IMAGEN 16:9 (gxtrad_ancho, de A) el EFB lógico sigue en 640×480 pero gxtrad emite la escena 3D con P0 y
 *    P1 × k (k = (640/480)·(H/W) ≈ 0,75: la x lógica del juego acaba en 320 + k·(x − 320)) y anota ese k en cada pareja
 *    (GxTradPersp.k; GxTrad.ancho_k el del frame). El casado con el CObj sigue con los valores DEL JUEGO (el registro); la cámara
 *    pintada lleva p0 y p1 × k de su pareja (o ancho_k si sale del CObj): con el viewport de pantalla entera (centro 320, el de la
 *    clase de escena) es exactamente esa compresión, y el marco (16:9) la estira a lo ancho: las cajas caen sobre los luchadores.
 *  Punto de mundo → píxel lógico del EFB (640×480, lo que presenta aurora): v = vista · (x, y, z, 1); w = −v.z;
 *  px = ox − 342 + sx · (p0·v.x + p1·v.z) / w; py = oy − 342 + sy · (p2·v.y + p3·v.z) / w (sy < 0: la y del mundo sube).
 *  Una esfera de radio r se pinta como la elipse de semiejes r·p0·|sx|/w y r·p2·|sy|/w (el aspecto del juego, 1,27, no es el
 *  4:3 de los 640×480: los píxeles no son cuadrados); una cápsula, como la envolvente convexa de las de sus dos extremos.
 *
 * QUÉ SE PINTA (como el visor 2D, port/src/visor/visor2d.c, con sus colores):
 *  - esferas de recepción (y cápsulas) de cada luchador, con el color del jugador; en gris, las desactivadas (bit 0 de +0x0:
 *    invulnerabilidad por hueso, fn_8003D2D4), que visor_leer solo cuenta y aquí se leen aparte con la misma geometría;
 *  - cajas de golpe: la cápsula de barrido p0 (frame anterior) → p1 (actual) con su radio; rojas si golpean (visor2d_golpea),
 *    naranjas si solo están ocupadas; las de distancia (radio < 0), solo el contorno.
 * Todo con relleno semitransparente, trazo del color y un borde oscuro fino por fuera para que se lea sobre cualquier escenario.
 * LUCHADORES QUE NO SE VEN. GameCfg.chr[] tiene también a los que están cargados pero fuera de la imagen: el clon de Naruto
 * aparcado en su sitio de salida (hueco 11), los compañeros que esperan en los modos por equipos… Sus esferas siguen «activas»
 * y el visor 2D las pinta, pero sobre la imagen ensuciaban (círculos sobre nadie). El juego no dibuja un modelo con los bits 0-1
 * de sus flags puestos (fn_80064C0C, scene_draw.c: `if (m->unk0 & 0x3) return;`; el modelo es c+0x110): con PINTAR_OCULTOS = 0,
 * de un luchador cuyo modelo no se dibuja solo se pinta algo si tiene cajas de golpe (está atacando sin verse). Medido: los de
 * la imagen llevan 0x00040810 y los aparcados 0x00040811, en 1 contra 1, por equipos y con 4 jugadores (RKO 11/11/26 20:30).
 * COSTE (test_visor_sobre, imagen de 960×720): vs_dibujar ~12 µs con 2 luchadores (22 esferas) y ~24 µs con 4; vs_cierre 2-3 µs
 * con la lectura de verdad (medido en el juego). Los rellenos van sin antialiasing y los trazos con grosor entero (la textura de
 * líneas de ImGui): con trazos de grosor fraccionario costaba el triple.
 *
 * Corre en el hilo principal, en la pila del host. C++20 sin excepciones ni RTTI.
 *
 * RKO (12/11/26 18:38) — T7.21b (C): lo pendiente del visor (contrato: entreno.h).
 *  - LAS OPCIONES. Colores (jugador[k] = rgb del jugador y su a multiplica las opacidades; caja_golpea / caja_ocupada = rgb y a =
 *    opacidad del relleno), relleno de las esferas, grosor del trazo y esferas apagadas se leen de eo_opciones() en cada vs_dibujar.
 *    Con los valores por defecto sale exactamente lo de T7.21a (A_ESFERA = lround(28/255 · 255), etc.). Los acompañantes (huecos 4-11)
 *    conservan el gris de visor2d y no dependen de la opción «acompanantes» (que solo quita sus líneas del panel): en los modos por
 *    equipos un hueco ≥ 4 puede ser el que pelea.
 *  - OCULTAR CON LOS MENÚS DEL JUEGO. Todas las pausas del juego con menú (la normal de fn_80014488, la del entrenamiento
 *    training_mode_menu_handler, la de depuración de SCON4 start_menu_debug, la del espectador fn_800459A4, la de las misiones
 *    mission_menu_handler y las de fn_8004318C / fn_80043954: src/game/code_80014480.c, code_80044b80.c, code_80042de8.c) llevan su
 *    estado en SlibPause lbl_80222FB0 (0x80222FB0 en G4NJDA y SG4JDA; slib.h): +0x2 «paso» vale 0xF (> 0) desde el START que la abre
 *    hasta el que la cierra, luego −4 / −10 y sube de uno en uno hasta 0 (cerrando: el juego sigue parado, pero el menú ya no se ve) y
 *    +0x6 «cuenta» es la de SLIB_SetPause (los parones: paso 8 con cuenta > 0, sin menú). Criterio: MENÚ ABIERTO = paso > 0 y
 *    cuenta = 0. MEDIDO (build/t721b/c/borrador.md §5: la FIFO y las capturas de conf_pausa_g4, conf_pausa_sg4, ssim_g4_entreno_libres
 *    y la pausa de depuración de sg4_entreno): el menú sale en la imagen k si se leyó «abierto» al cerrar la copia k − 2, uno MÁS
 *    que la geometría (el juego dibuja el menú con un frame de retraso: al abrir, la imagen k − 1 aún sale sin él; al cerrar, la k − 1
 *    aún lo lleva). Se lee en cada cierre (vs_cierre o, con la capa de cajas apagada, vs_menu_cierre: los paneles sobre la imagen
 *    también se quitan) y no en la pausa del port.
 *  - EL RASTRO DE LOS FRAMES ACTIVOS. Al pasar cada instantánea a «la de la imagen» se apunta, por luchador, la cápsula de cada caja
 *    que golpea (las que se pintan en rojo: visor2d_golpea y radio ≥ 0) en ese frame, en coordenadas de mundo, hasta RASTRO_MAX frames.
 *    Ejecución (como visor_fd.c): la misma acción en curso con fa que no vuelve atrás; un frame «parado» (misma acción, fa y
 *    temporizadores del golpe, vel ≠ 0: los parones del golpe) no se apunta otra vez, ni uno idéntico al anterior (pausa del juego).
 *    El rastro se borra cuando empieza OTRO ataque: una ejecución nueva que es ataque desde su primera fila (bits 0xC0000000 de
 *    +0x128) o el primer frame activo de una ejecución distinta de la del rastro. Se pinta (con rastro = 1) debajo de las cajas vivas,
 *    del color de la caja que golpea, con opacidad decreciente del más nuevo al más viejo, como mucho rastro_frames; el frame activo
 *    de la imagen no se repite (es la caja viva).
 * Depuración: SCON4_VENTANA_CAJAS_TSV=RUTA (una fila por cierre: frame de la imagen, menú y SlibPause, luchadores y rastro de cada
 * uno) y, con SCON4_VENTANA_PANEL_COSTE=1, el coste de vs_cierre y vs_dibujar al salir. */
extern "C" {
#include "os/visor_data.h" /* C sin guardas de C++: visor_leer tiene que enlazar como C (antes que sobre.h, que también lo incluye) */
}
#include "entreno.h" /* eo_opciones (T7.21b) */
#include "sobre.h"
#include "textos.h" /* RKO (15/11/26 12:17) — T8.3b (B): tx(): la etiqueta del agarre en español o en inglés */

#include "visor2d.h" /* visor2d_golpea, visor2d_color_*: los mismos criterios y colores que el visor 2D */

#include <imgui.h>

#include <algorithm>
#include <chrono>
#include <cmath>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>

namespace {

/* ------------------------------------------------------------------ lo que se afina en la sesión ---- */
constexpr float TRAZO = 1.6f;          /* grosor del trazo de color (px de ImGui con ui = 1; × m->ui y redondeado a píxeles enteros) */
constexpr float BORDE = 1.0f;          /* borde oscuro a cada lado del trazo (igual: × m->ui, entero, mínimo 1) */
constexpr int A_BORDE = 150;           /* opacidad del borde oscuro (0-255) */
constexpr int A_ESFERA = 28;           /* relleno de las esferas de recepción (se suman donde se solapan: bajo, para no tapar al personaje) */
constexpr int A_ESFERA_TRAZO = 215;    /* trazo de las esferas */
constexpr int A_APAGADA = 16;          /* relleno de las esferas desactivadas (gris) */
constexpr int A_APAGADA_TRAZO = 150;
constexpr int A_GOLPEA = 105;          /* relleno de la caja que golpea (rojo) */
constexpr int A_OCUPADA = 60;          /* relleno de la caja ocupada (naranja) */
constexpr int A_CAJA_TRAZO = 240;
constexpr float PUNTO_CAJA = 2.2f;     /* radio del punto que marca la posición actual (p1) de cada caja */
constexpr bool PINTAR_OCULTOS = false; /* true = también los luchadores cuyo modelo no se dibuja (como el visor 2D); false = de esos, solo los que atacan */
constexpr ImU32 COL_APAGADA = IM_COL32(140, 140, 148, 255); /* gris medio (el gris claro de visor2d es el de los acompañantes) */
constexpr int SEG_MIN = 12, SEG_MAX = 40; /* lados de un círculo entero según su radio en píxeles (lados(): 8 + r / 2) */
constexpr float W_MIN = 0.1f;          /* distancia mínima a la cámara (unidades de mundo): lo de más cerca se recorta o se quita */
constexpr float RADIO_MAX = 6.0f;      /* un radio proyectado de más de RADIO_MAX × alto de la imagen no se pinta (cámara dentro) */
/* RKO (12/11/26 18:38) — T7.21b (C): el rastro de los frames activos */
constexpr int RASTRO_MAX = 30;         /* frames activos que se guardan por luchador (rastro_frames va de 1 a 30: entreno.h) */
constexpr int RASTRO_CAJAS = 8;        /* cajas por frame que se guardan (un golpe lleva 1-4) */
constexpr float RASTRO_A_NUEVO = 0.80f; /* opacidad del frame más nuevo del rastro (× las de la caja viva: relleno y trazo) */
constexpr float RASTRO_A_VIEJO = 0.22f; /* y del más viejo */
/* RKO (12/11/26 20:58) — T7.21b (sesión con el usuario: «el rastro dura demasiado, redúcelo a la mitad»): hasta entonces se quedaba hasta el
 * siguiente ataque. Ahora se desvanece y desaparece RASTRO_VIDA frames (de la imagen) después de su último frame activo. */
constexpr uint32_t RASTRO_VIDA = 30;

/* ------------------------------------------------------------------ direcciones de la consola (G4NJDA y SG4JDA: las mismas) ---- */
constexpr uint32_t MEM1 = 0x80000000u;
constexpr uint32_t GOBJ_PLINK_MAX = 0x80277A80u; /* lbl_80277A80: u8 p_link_max (gobj.h) */
constexpr uint32_t GOBJ_PLINK_1OS = 0x80277AA4u; /* lbl_80277AA4: puntero a la tabla del primer GObj de cada p_link */
constexpr uint32_t GOBJ_TIPO_COBJ = 0x80277AC3u; /* lbl_80277AC3: u8, el tipo de objeto de GObj que es un CObj */
constexpr uint32_t GOBJ_MAX_NODOS = 4096;        /* tope del recorrido (una lista rota no cuelga) */
constexpr uint32_t PAUSA_JUEGO = 0x80222FB0u;    /* lbl_80222FB0 (SlibPause, slib.h): +0x0 valor, +0x2 paso, +0x4 bloqueo, +0x6 cuenta */
/* HSD_GObj: +0x00 clasificador (u16), +0x06 tipo de objeto, +0x08 siguiente, +0x28 objeto. HSD_CObj (cobj.c): +0x0C viewport
 * (izquierda, derecha, arriba, abajo), +0x38 cerca, +0x3C lejos, +0x40 proyección (perspectiva: fov en grados, aspecto), +0x50 tipo
 * (1 perspectiva), +0x54 matriz de vista 3×4. Nodo de esferas (c+0x16C): +0x34 cuántas, +0x3C tabla de entradas de 0x40 B. */

struct Apagada { /* esfera de recepción desactivada (no va en VisorFrame) */
    float c0[3], c1[3], radio;
    uint8_t capsula;
};
struct Apagadas {
    int n = 0;
    Apagada e[VISOR_MAX_CAJAS];
};

struct Instantanea {
    VisorFrame f{};                 /* f.frame = el frame lógico cuyo estado es (el contador al leer) */
    Apagadas off[VISOR_NSLOT]{};    /* por luchador de f (mismo índice) */
    bool oculto[VISOR_NSLOT]{};     /* por luchador de f: el juego no dibuja su modelo (bits 0-1 de los flags de c+0x110) o no lo tiene */
    bool hay = false;               /* leída (aunque no haya combate: f.n = 0) */
    /* la cámara que usará el dibujo siguiente: el CObj, su vista y la perspectiva que se espera (para casarla con el traductor) */
    uint32_t cobj = 0;
    float vista[12]{};
    bool persp = false;             /* el CObj es de perspectiva: e0 y e2 = p0 y p2 esperados */
    float e0 = 0.f, e2 = 0.f;
    float cobj_proy[6]{}, cobj_vp[6]{}; /* proyección y viewport calculados del CObj (solo si el traductor no vio ninguna) */
    bool cobj_calc = false;
    /* RKO (12/11/26 18:38) — T7.21b (C): la pausa del juego (SlibPause) al leer (para SCON4_VENTANA_CAJAS_TSV) */
    int16_t p_valor = 0, p_paso = 0, p_cuenta = 0;
    /* RKO (13/11/26 19:12) — T7.23 (A): la extensión (proyectiles; agarres de B) leída en el mismo cierre que f, solo si alguna capa nueva está
     * encendida (x.que dice qué se leyó; con todo apagado, x.que = 0 y no se pinta nada). Mismo retraso de un cierre que f. */
    VisorExtra x{};
};
/* RKO (12/11/26 18:38) — T7.21b (C): el rastro de un luchador (por hueco) */
struct RastroCaja {
    float p0[3], p1[3], radio;
};
struct RastroFrame {
    uint32_t frame; /* f.frame de la instantánea */
    int n;
    RastroCaja c[RASTRO_CAJAS];
};
struct Rastro {
    bool presente = false;       /* estaba en la instantánea anterior */
    int32_t curso = 0, fa = 0, vel = 0, g_espera = 0, g_dur = 0; /* su fila anterior (lo que mira visor_fd.c) */
    uint32_t ej = 0;             /* número de la ejecución en curso */
    uint32_t ej_rastro = 0;      /* la ejecución a la que pertenece el rastro */
    int n = 0, cab = 0;          /* anillo: el más viejo en f[cab], el más nuevo en f[(cab + n − 1) % RASTRO_MAX] */
    RastroFrame f[RASTRO_MAX];
};
struct Coste {
    uint64_t n = 0;
    double suma = 0, max = 0; /* µs */
};
struct Estado {
    Instantanea b[2];
    int ver = 0;                    /* b[ver]: la de la imagen que se ve; b[ver ^ 1]: la pendiente (para la imagen siguiente) */
    VsCamara cam{};                 /* la cámara de b[ver] */
    /* RKO (12/11/26 18:38) — T7.21b (C) */
    Rastro rastro[VISOR_NSLOT];
    bool rastro_hay = false;        /* rastro_frame vale */
    uint32_t rastro_frame = 0;      /* la última instantánea apuntada */
    bool menu_k0 = false, menu_k1 = false, menu_k2 = false; /* menú abierto leído en este cierre, en el anterior y en el de antes: el
                                                               de la imagen de este cierre es menu_k2 */
    bool iniciado = false, medir = false;
    FILE* tsv = nullptr;            /* SCON4_VENTANA_CAJAS_TSV */
    Coste c_cierre, c_dibujar;
};
Estado g;

/* ------------------------------------------------------------------ lectura de la RAM de consola (solo lectura) ---- */
bool ok(const GxMemView* m, uint32_t a, uint32_t n) {
    return m && m->base && a >= MEM1 && a - MEM1 <= m->size && n <= m->size - (a - MEM1);
}
uint32_t u32_(const GxMemView* m, uint32_t a) {
    if (!ok(m, a, 4)) return 0;
    const uint8_t* p = m->base + (a - MEM1);
    return (uint32_t)p[0] << 24 | (uint32_t)p[1] << 16 | (uint32_t)p[2] << 8 | p[3];
}
uint32_t u16_(const GxMemView* m, uint32_t a) {
    if (!ok(m, a, 2)) return 0;
    const uint8_t* p = m->base + (a - MEM1);
    return (uint32_t)p[0] << 8 | p[1];
}
uint32_t u8_(const GxMemView* m, uint32_t a) { return ok(m, a, 1) ? m->base[a - MEM1] : 0; }
float f32_(const GxMemView* m, uint32_t a) {
    const uint32_t w = u32_(m, a);
    float f;
    std::memcpy(&f, &w, 4);
    return f;
}
float de_bits(uint32_t w) {
    float f;
    std::memcpy(&f, &w, 4);
    return f;
}

/* El CObj de la escena: el objeto del primer GObj de clasificador 0 (fn_801D8E20(0), como fn_8001D71C); 0 si no hay o no es un
 * CObj legible. */
uint32_t cobj_escena(const GxMemView* m) {
    const uint32_t tabla = u32_(m, GOBJ_PLINK_1OS), max = u8_(m, GOBJ_PLINK_MAX), tipo = u8_(m, GOBJ_TIPO_COBJ);
    uint32_t nodos = 0;
    if (!ok(m, tabla, 4 * (max + 1))) return 0;
    for (uint32_t i = 0; i <= max; i++) {
        for (uint32_t go = u32_(m, tabla + 4 * i); go != 0; go = u32_(m, go + 8)) {
            if (!ok(m, go, 0x38) || ++nodos > GOBJ_MAX_NODOS) return 0;
            if (u16_(m, go) != 0) continue;
            const uint32_t c = u32_(m, go + 0x28);
            return u8_(m, go + 6) == tipo && ok(m, c, 0x8C) ? c : 0;
        }
    }
    return 0;
}

/* La proyección del traductor para la imagen que se cierra: la entrada de tr->es.persp que casa con la perspectiva esperada del CObj
 * (e0, e2) y, entre las que casan (o entre todas si ninguna), la de más vértices. -1 si el traductor no vio ninguna. *casa = 1 si
 * casó con el CObj. */
int elegir_persp(const GxTrad* tr, const Instantanea& s, int* casa) {
    *casa = 0;
    if (!tr || tr->es.n_persp == 0) return -1;
    int mejor = -1, mejor_casa = -1;
    for (uint32_t i = 0; i < tr->es.n_persp && i < GXTRAD_NPERSP; i++) {
        const GxTradPersp& p = tr->es.persp[i];
        if (mejor < 0 || p.vertices > tr->es.persp[mejor].vertices) mejor = (int)i;
        if (!s.persp) continue;
        const float p0 = de_bits(p.proy[0]), p1 = de_bits(p.proy[1]), p2 = de_bits(p.proy[2]), p3 = de_bits(p.proy[3]);
        if (std::fabs(p0 - s.e0) <= 1e-3f * s.e0 && std::fabs(p2 - s.e2) <= 1e-3f * s.e2 && std::fabs(p1) < 1e-6f &&
            std::fabs(p3) < 1e-6f && (mejor_casa < 0 || p.vertices > tr->es.persp[mejor_casa].vertices))
            mejor_casa = (int)i;
    }
    if (mejor_casa >= 0) {
        *casa = 1;
        return mejor_casa;
    }
    return mejor;
}

bool finitos(const float* v, int n) {
    for (int i = 0; i < n; i++)
        if (!std::isfinite(v[i])) return false;
    return true;
}

/* C_MTXLookAt (port/src/os/mtx.c) con floats del host: la vista que haría HSD_CObjSetupViewingMtx con este ojo, up y objetivo */
bool mirar(const float* ojo, const float* up, const float* obj, float* M) {
    float l[3] = {ojo[0] - obj[0], ojo[1] - obj[1], ojo[2] - obj[2]};
    float n = std::sqrt(l[0] * l[0] + l[1] * l[1] + l[2] * l[2]);
    if (!(n > 0.f)) return false;
    for (float& x : l) x /= n;
    float r[3] = {up[1] * l[2] - up[2] * l[1], up[2] * l[0] - up[0] * l[2], up[0] * l[1] - up[1] * l[0]};
    n = std::sqrt(r[0] * r[0] + r[1] * r[1] + r[2] * r[2]);
    if (!(n > 0.f)) return false;
    for (float& x : r) x /= n;
    const float u[3] = {l[1] * r[2] - l[2] * r[1], l[2] * r[0] - l[0] * r[2], l[0] * r[1] - l[1] * r[0]};
    const float* fila[3] = {r, u, l};
    for (int i = 0; i < 3; i++) {
        M[4 * i] = fila[i][0], M[4 * i + 1] = fila[i][1], M[4 * i + 2] = fila[i][2];
        M[4 * i + 3] = -(ojo[0] * fila[i][0] + ojo[1] * fila[i][1] + ojo[2] * fila[i][2]);
    }
    return true;
}

/* roll2upvec (cobj.c): el up perpendicular a la mirada, girado −roll alrededor de ella */
bool up_del_roll(const float* ojo, const float* obj, float roll, float* up) {
    float d[3] = {obj[0] - ojo[0], obj[1] - ojo[1], obj[2] - ojo[2]};
    float n = std::sqrt(d[0] * d[0] + d[1] * d[1] + d[2] * d[2]);
    if (!(n > 0.f)) return false;
    for (float& x : d) x /= n;
    float p[3];
    if (1.f - std::fabs(d[1]) < 0.0001f) { /* mirada casi vertical (lbl_8027BFC0) */
        const float len = std::sqrt(d[1] * d[1] + d[2] * d[2]), k = -d[0] / len;
        p[0] = len, p[1] = d[1] * k, p[2] = d[2] * k;
    } else {
        const float len = std::sqrt(d[0] * d[0] + d[2] * d[2]), k = -d[1] / len;
        p[0] = d[0] * k, p[1] = len, p[2] = d[2] * k;
    }
    /* giro de −roll alrededor de d (Rodrigues; PSMTXRotAxisRad + PSMTXMultVecSR) */
    const float c = std::cos(-roll), s = std::sin(-roll), dp = d[0] * p[0] + d[1] * p[1] + d[2] * p[2];
    const float x[3] = {d[1] * p[2] - d[2] * p[1], d[2] * p[0] - d[0] * p[2], d[0] * p[1] - d[1] * p[0]};
    for (int i = 0; i < 3; i++) up[i] = p[i] * c + x[i] * s + d[i] * dp * (1.f - c);
    n = std::sqrt(up[0] * up[0] + up[1] * up[1] + up[2] * up[2]);
    if (!(n > 0.f)) return false;
    for (int i = 0; i < 3; i++) up[i] /= n;
    return true;
}

/* Al cerrar una copia: el CObj de la escena y la vista que usará el DIBUJO SIGUIENTE (cabecera, «LA CÁMARA»): la matriz del CObj
 * tal cual si está limpia (o es de vista fija: bit 1 de +0x8) y, si está sucia, la que rehará SetCurrent. Además, lo que hace falta
 * del CObj para elegir la proyección cuando llegue su imagen. */
void leer_vista(const GxMemView* m, Instantanea* s) {
    s->cobj = 0, s->persp = false, s->cobj_calc = false;
    const uint32_t c = cobj_escena(m);
    if (c == 0) return;
    for (int i = 0; i < 12; i++) s->vista[i] = f32_(m, c + 0x54 + 4u * (uint32_t)i);
    const uint32_t fl = u32_(m, c + 8), wo = u32_(m, c + 0x24), wi = u32_(m, c + 0x28);
    const bool sucia = (fl & 0x40000000u) || (ok(m, wo, 0x20) && (u32_(m, wo + 8) & 2)) || (ok(m, wi, 0x20) && (u32_(m, wi + 8) & 2));
    if (!(fl & 2) && sucia && ok(m, wo, 0x20) && ok(m, wi, 0x20) && !((u32_(m, wo + 8) | u32_(m, wi + 8)) & 1)) {
        float ojo[3], obj[3], up[3], M[12];
        for (uint32_t i = 0; i < 3; i++) ojo[i] = f32_(m, wo + 0xC + 4 * i), obj[i] = f32_(m, wi + 0xC + 4 * i), up[i] = f32_(m, c + 0x2C + 4 * i);
        bool hay_up = true;
        if (!(fl & 1)) hay_up = up_del_roll(ojo, obj, up[0], up);
        if (!hay_up) up[0] = 0.f, up[1] = 1.f, up[2] = 0.f; /* como HSD_CObjSetupViewingMtx */
        if (mirar(ojo, up, obj, M) && finitos(M, 12)) std::memcpy(s->vista, M, sizeof M);
    }
    if (!finitos(s->vista, 12)) return;
    s->cobj = c;
    if (u8_(m, c + 0x50) != 1) return;
    const float fov = f32_(m, c + 0x40), asp = f32_(m, c + 0x44), n = f32_(m, c + 0x38), f = f32_(m, c + 0x3C);
    const float t = std::tan(fov * 3.14159265358979f / 360.f);
    if (!std::isfinite(t) || !(t > 1e-6f) || !std::isfinite(asp) || !(asp > 1e-6f)) return;
    s->persp = true, s->e2 = 1.f / t, s->e0 = s->e2 / asp;
    /* por si el traductor no ve ninguna perspectiva: la del CObj (C_MTXPerspective) con su viewport a escala 1 (GXSetViewport) */
    const float l = f32_(m, c + 0x0C), r = f32_(m, c + 0x10), ar = f32_(m, c + 0x14), ab = f32_(m, c + 0x18);
    if (!(f > n)) return;
    s->cobj_proy[0] = s->e0, s->cobj_proy[1] = 0.f, s->cobj_proy[2] = s->e2, s->cobj_proy[3] = 0.f;
    s->cobj_proy[4] = -n / (f - n), s->cobj_proy[5] = -(f * n) / (f - n);
    s->cobj_vp[0] = (r - l) / 2.f, s->cobj_vp[1] = -(ab - ar) / 2.f, s->cobj_vp[2] = 16777215.f;
    s->cobj_vp[3] = l + (r - l) / 2.f + 342.f, s->cobj_vp[4] = ar + (ab - ar) / 2.f + 342.f, s->cobj_vp[5] = 16777215.f;
    s->cobj_calc = finitos(s->cobj_proy, 6) && finitos(s->cobj_vp, 6);
}

/* La cámara de la imagen que se cierra: la vista de su instantánea y la proyección y el viewport de su FIFO (el traductor) */
void poner_camara(const GxTrad* tr, const Instantanea& s, VsCamara* cam) {
    std::memset(cam, 0, sizeof *cam);
    if (!s.hay || s.cobj == 0) return;
    cam->cobj = s.cobj;
    std::memcpy(cam->vista, s.vista, sizeof cam->vista);
    int casa = 0;
    const int k = elegir_persp(tr, s, &casa);
    float ancho = 1.f; /* RKO (13/11/26 07:40) — T7.22b (C): la compresión horizontal con que se emitió (1 en 4:3) */
    if (k >= 0) {
        for (int i = 0; i < 6; i++) cam->proy[i] = de_bits(tr->es.persp[k].proy[i]), cam->vp[i] = de_bits(tr->es.persp[k].vp[i]);
        cam->origen = casa ? 1 : 2;
        ancho = tr->es.persp[k].k;
    } else if (s.cobj_calc) {
        std::memcpy(cam->proy, s.cobj_proy, sizeof cam->proy);
        std::memcpy(cam->vp, s.cobj_vp, sizeof cam->vp);
        cam->origen = 3;
        if (tr != nullptr && tr->es.ancho) ancho = tr->es.ancho_k;
    } else {
        return;
    }
    if (std::isfinite(ancho) && ancho > 0.f && ancho != 1.f) cam->proy[0] *= ancho, cam->proy[1] *= ancho;
    cam->valida = finitos(cam->vista, 12) && finitos(cam->proy, 6) && finitos(cam->vp, 6) && cam->proy[0] != 0.f &&
                  cam->proy[2] != 0.f && cam->vp[0] != 0.f && cam->vp[1] != 0.f;
}

/* v = M · p con la matriz 3×4 de HSD de la consola; false si no se puede leer (como vd_mtx de visor_data.c) */
bool mtx(const GxMemView* m, uint32_t M, const float* p, float* v) {
    if (!ok(m, M, 0x30)) return false;
    for (uint32_t i = 0; i < 3; i++) {
        const uint32_t r = M + 0x10u * i;
        v[i] = f32_(m, r) * p[0] + f32_(m, r + 4) * p[1] + f32_(m, r + 8) * p[2] + f32_(m, r + 0xC);
    }
    return true;
}

/* Las esferas de recepción DESACTIVADAS de un luchador (bit 0 de +0x0 puesto y bit 1 no: fn_8003D2D4 las apaga por hueso), con la
 * misma geometría que vd_esferas (visor_data.c) da a las activas. visor_leer solo las cuenta (esferas_off). */
void leer_apagadas(const GxMemView* m, uint32_t chr, Apagadas* a) {
    a->n = 0;
    const uint32_t nodo = u32_(m, chr + 0x16C);
    if (!ok(m, nodo, 0x40)) return;
    const int32_t n = (int32_t)u32_(m, nodo + 0x34);
    const uint32_t tab = u32_(m, nodo + 0x3C);
    if (n <= 0 || n > 0x40 || !ok(m, tab, (uint32_t)n * 0x40u)) return;
    for (int32_t i = 0; i < n; i++) {
        const uint32_t e = tab + 0x40u * (uint32_t)i, w = u32_(m, e), M = u32_(m, e + 4);
        if ((w & 3) != 1) continue;
        Apagada& s = a->e[a->n];
        float p[3];
        s.radio = f32_(m, e + 0x2C);
        s.capsula = 0;
        if ((w & 4) && (w & 0x800) && ok(m, M, 0x30)) {
            s.c0[0] = f32_(m, M + 0xC), s.c0[1] = f32_(m, M + 0x1C), s.c0[2] = f32_(m, M + 0x2C);
        } else {
            for (uint32_t k = 0; k < 3; k++) p[k] = f32_(m, e + 0x20 + 4u * k);
            if (!mtx(m, M, p, s.c0)) std::memcpy(s.c0, p, sizeof p);
            if (w & 8) {
                s.capsula = 1;
                for (uint32_t k = 0; k < 3; k++) p[k] = f32_(m, e + 0x30 + 4u * k);
                if (!mtx(m, M, p, s.c1)) std::memcpy(s.c1, p, sizeof p);
            }
        }
        if (!finitos(s.c0, 3) || !std::isfinite(s.radio) || (s.capsula && !finitos(s.c1, 3))) continue;
        a->n++;
    }
}

/* ------------------------------------------------------------------ proyección ---- */
struct Vista { /* un punto en el espacio de la cámara */
    float x, y, w; /* w = distancia delante de la cámara (−z) */
};
Vista a_vista(const VsCamara& c, const float p[3]) {
    const float* M = c.vista;
    return {M[0] * p[0] + M[1] * p[1] + M[2] * p[2] + M[3], M[4] * p[0] + M[5] * p[1] + M[6] * p[2] + M[7],
            -(M[8] * p[0] + M[9] * p[1] + M[10] * p[2] + M[11])};
}
/* espacio de la cámara → píxel lógico del EFB (w > 0) */
void a_efb(const VsCamara& c, const Vista& v, float* px, float* py) {
    *px = c.vp[3] - 342.f + c.vp[0] * (c.proy[0] * v.x - c.proy[1] * v.w) / v.w;
    *py = c.vp[4] - 342.f + c.vp[1] * (c.proy[2] * v.y - c.proy[3] * v.w) / v.w;
}

/* ------------------------------------------------------------------ dibujo ---- */
struct Lienzo {
    ImDrawList* dl;
    const VsCamara* cam;
    float x0, y0, kx, ky; /* píxel lógico del EFB → ImGui: (x0 + px · kx, y0 + py · ky) */
    float x1, y1;         /* la esquina de abajo a la derecha de la imagen en ImGui */
    float ax;             /* semieje x / semieje y de una esfera en ImGui (píxeles no cuadrados) */
    float ry;             /* semieje y en ImGui de una esfera de radio 1 a distancia 1 */
    float ui, alto;
    float g_trazo, g_borde; /* grosores en píxeles ENTEROS: ImGui pinta las líneas de grosor entero con su textura de líneas (la mitad
                               de vértices y sin las cuentas de las normales; medido: vs_dibujar a la mitad) */
    ImVec2 pts[2 * SEG_MAX + 8]; /* contorno(): como mucho dos arcos de SEG_MAX lados más su punto de cierre */
};

ImU32 con_alfa(ImU32 col, int a) { return (col & ~IM_COL32_A_MASK) | ((ImU32)a << IM_COL32_A_SHIFT); }
ImU32 de_sdl(SDL_Color c) { return IM_COL32(c.r, c.g, c.b, 255); }

int lados(float r) {
    const int n = (int)(8.f + r * 0.5f);
    return n < SEG_MIN ? SEG_MIN : n > SEG_MAX ? SEG_MAX : n;
}

/* El contorno (convexo, en el sentido de las agujas en pantalla) de la envolvente de dos círculos en el espacio «isótropo» (x de
 * ImGui / ax): un círculo si uno contiene al otro. Devuelve cuántos puntos deja en L.pts, ya en ImGui. */
int contorno(Lienzo& L, float ux0, float vy0, float r0, float ux1, float vy1, float r1) {
    const float dx = ux1 - ux0, dy = vy1 - vy0, d = std::sqrt(dx * dx + dy * dy);
    int n = 0;
    /* los puntos de un arco girando un vector paso a paso (dos senos y dos cosenos por arco, no por punto) */
    auto arco = [&](float cx, float cy, float r, float a0, float a1, int seg, bool cerrar) {
        const float paso = (a1 - a0) / (float)seg, c = std::cos(paso), s = std::sin(paso);
        float x = r * std::cos(a0), y = r * std::sin(a0);
        for (int i = 0; i < seg + (cerrar ? 1 : 0); i++) {
            L.pts[n++] = ImVec2((cx + x) * L.ax, cy + y);
            const float t = x * c - y * s;
            y = x * s + y * c, x = t;
        }
    };
    const float dos_pi = 6.28318530718f;
    if (d + (r0 < r1 ? r0 : r1) <= (r0 > r1 ? r0 : r1) + 1e-3f) { /* un círculo contiene al otro */
        const bool c0 = r0 >= r1;
        const float r = c0 ? r0 : r1;
        arco(c0 ? ux0 : ux1, c0 ? vy0 : vy1, r, 0.f, dos_pi, lados(r), false);
        return n;
    }
    const float th = std::atan2(dy, dx);
    float co = (r0 - r1) / d;
    co = co < -1.f ? -1.f : co > 1.f ? 1.f : co;
    const float fi = std::acos(co); /* los puntos de tangencia están en th ± fi en los dos círculos */
    const int s1 = (int)std::ceil((float)lados(r1) * (2.f * fi) / dos_pi), s0 = (int)std::ceil((float)lados(r0) * (dos_pi - 2.f * fi) / dos_pi);
    arco(ux1, vy1, r1, th - fi, th + fi, s1 < 1 ? 1 : s1, true);
    arco(ux0, vy0, r0, th + fi, th - fi + dos_pi, s0 < 1 ? 1 : s0, true);
    return n;
}

/* Una cápsula de mundo a → b de radio r (una esfera si a == b): relleno (alfa a_rel; 0 = sin relleno), borde oscuro y trazo */
void capsula(Lienzo& L, const float a[3], const float b[3], float r, ImU32 col, int a_rel, int a_trazo, int a_borde = A_BORDE) {
    const VsCamara& c = *L.cam;
    Vista va = a_vista(c, a), vb = a_vista(c, b);
    if (!std::isfinite(va.x + va.y + va.w + vb.x + vb.y + vb.w) || !std::isfinite(r)) return;
    if (va.w < W_MIN && vb.w < W_MIN) return; /* detrás de la cámara */
    if (va.w < W_MIN || vb.w < W_MIN) {       /* la cruza: se recorta el eje en W_MIN */
        Vista& d = va.w < W_MIN ? va : vb;
        const Vista& o = va.w < W_MIN ? vb : va;
        const float t = (W_MIN - d.w) / (o.w - d.w);
        d.x += (o.x - d.x) * t, d.y += (o.y - d.y) * t, d.w = W_MIN;
    }
    float xa, ya, xb, yb;
    a_efb(c, va, &xa, &ya);
    a_efb(c, vb, &xb, &yb);
    const float ra = r * L.ry / va.w, rb = r * L.ry / vb.w;
    if (ra > RADIO_MAX * L.alto || rb > RADIO_MAX * L.alto) return;
    const float Xa = L.x0 + xa * L.kx, Ya = L.y0 + ya * L.ky, Xb = L.x0 + xb * L.kx, Yb = L.y0 + yb * L.ky;
    { /* fuera de la imagen entera (con el trazo): ni un vértice */
        const float g = L.g_borde, rxa = ra * L.ax, rxb = rb * L.ax;
        if ((Xa + rxa > Xb + rxb ? Xa + rxa : Xb + rxb) + g < L.x0 || (Xa - rxa < Xb - rxb ? Xa - rxa : Xb - rxb) - g > L.x1 ||
            (Ya + ra > Yb + rb ? Ya + ra : Yb + rb) + g < L.y0 || (Ya - ra < Yb - rb ? Ya - ra : Yb - rb) - g > L.y1)
            return;
    }
    const int n = contorno(L, Xa / L.ax, Ya, ra, Xb / L.ax, Yb, rb);
    if (n < 3) return;
    if (a_rel > 0) L.dl->AddConvexPolyFilled(L.pts, n, con_alfa(col, a_rel));
    if (a_borde > 0) L.dl->AddPolyline(L.pts, n, IM_COL32(0, 0, 0, a_borde), ImDrawFlags_Closed, L.g_borde);
    if (a_trazo > 0) L.dl->AddPolyline(L.pts, n, con_alfa(col, a_trazo), ImDrawFlags_Closed, L.g_trazo);
}

/* un punto de mundo como un disco pequeño de radio fijo en pantalla */
void punto(Lienzo& L, const float p[3], ImU32 col) {
    const Vista v = a_vista(*L.cam, p);
    if (!(v.w >= W_MIN) || !std::isfinite(v.x + v.y)) return;
    float x, y;
    a_efb(*L.cam, v, &x, &y);
    const ImVec2 c(L.x0 + x * L.kx, L.y0 + y * L.ky);
    if (c.x < L.x0 - 8.f * L.ui || c.x > L.x1 + 8.f * L.ui || c.y < L.y0 - 8.f * L.ui || c.y > L.y1 + 8.f * L.ui) return;
    L.dl->AddCircleFilled(c, (PUNTO_CAJA + BORDE) * L.ui, IM_COL32(0, 0, 0, A_BORDE), 12);
    L.dl->AddCircleFilled(c, PUNTO_CAJA * L.ui, col, 12);
}

/* ------------------------------------------------------------------ RKO (12/11/26 18:38) — T7.21b (C): opciones, menú y rastro ---- */
double ahora_us() {
    return std::chrono::duration<double, std::micro>(std::chrono::steady_clock::now().time_since_epoch()).count();
}
void anotar(Coste& c, double us) {
    c.n++, c.suma += us;
    if (us > c.max) c.max = us;
}
void al_salir() {
    if (g.tsv != nullptr) std::fclose(g.tsv), g.tsv = nullptr;
    if (g.medir)
        std::fprintf(stderr, "scon4: cajas: vs_cierre %.2f µs de media (máx. %.1f, %llu llamadas); vs_dibujar %.2f µs de media (máx. %.1f, "
                             "%llu llamadas)\n",
                     g.c_cierre.n ? g.c_cierre.suma / (double)g.c_cierre.n : 0.0, g.c_cierre.max, (unsigned long long)g.c_cierre.n,
                     g.c_dibujar.n ? g.c_dibujar.suma / (double)g.c_dibujar.n : 0.0, g.c_dibujar.max, (unsigned long long)g.c_dibujar.n);
}
void iniciar() {
    g.iniciado = true;
    const char* v = std::getenv("SCON4_VENTANA_PANEL_COSTE");
    g.medir = v != nullptr && *v != '\0' && std::strcmp(v, "0") != 0;
    v = std::getenv("SCON4_VENTANA_CAJAS_TSV");
    if (v != nullptr && *v != '\0') {
        g.tsv = std::fopen(v, "w");
        if (g.tsv == nullptr) std::fprintf(stderr, "scon4: cajas: SCON4_VENTANA_CAJAS_TSV: no se puede escribir %s\n", v);
        else std::fprintf(g.tsv, "frame\thay\tmenu\tp_valor\tp_paso\tp_cuenta\tn\trastro\n");
    }
    if (g.medir || g.tsv != nullptr) std::atexit(al_salir);
}

/* el color de un jugador (P1-P4: de las opciones; su a multiplica las opacidades) o el gris de los acompañantes */
ImU32 color_jugador(const EntrenoOpciones* o, int hueco, float* mult) {
    if (hueco >= 0 && hueco < 4) {
        const EoColor& c = o->jugador[hueco];
        *mult = (float)c.a / 255.f;
        return IM_COL32(c.r, c.g, c.b, 255);
    }
    *mult = 1.f;
    return de_sdl(visor2d_color_jugador(hueco));
}
int por(int a, float k) { return std::clamp((int)std::lround((float)a * k), 0, 255); }

/* Una instantánea más («la de la imagen»): apunta los frames activos de cada luchador en su rastro (cabecera, «EL RASTRO»). */
void rastro_reiniciar() {
    for (Rastro& r : g.rastro) r.presente = false, r.n = 0, r.cab = 0;
    g.rastro_hay = false;
}
void rastro_paso(const Instantanea& ins) {
    if (!ins.hay || ins.f.n <= 0) {
        rastro_reiniciar();
        return;
    }
    if (g.rastro_hay && ins.f.frame == g.rastro_frame) return; /* la misma imagen (una copia sin frame lógico nuevo) */
    if (g.rastro_hay && ins.f.frame != g.rastro_frame + 1u) rastro_reiniciar(); /* un salto: lo de antes ya no es de este combate */
    g.rastro_hay = true, g.rastro_frame = ins.f.frame;
    bool visto[VISOR_NSLOT] = {};
    for (int i = 0; i < ins.f.n; i++) {
        const VisorLuchador& l = ins.f.l[i];
        if (l.hueco < 0 || l.hueco >= VISOR_NSLOT) continue;
        Rastro& R = g.rastro[l.hueco];
        visto[l.hueco] = true;
        const bool nueva = !R.presente || l.curso != R.curso || l.fa < R.fa;
        const bool parado = !nueva && l.fa == R.fa && l.vel != 0 && l.g_espera == R.g_espera && l.g_dur == R.g_dur;
        if (nueva) {
            R.ej++;
            if (l.f128 & 0xC0000000u) R.n = 0, R.cab = 0, R.ej_rastro = R.ej; /* empieza otro ataque: el rastro se borra */
        }
        if (visor2d_golpea(&l) && l.n_cajas > 0 && !parado) {
            RastroFrame e;
            e.frame = ins.f.frame, e.n = 0;
            for (int k = 0; k < l.n_cajas && e.n < RASTRO_CAJAS; k++) {
                const VisorCaja& b = l.cajas[k];
                if (b.radio < 0.f) continue; /* las de distancia no golpean (se pintan naranjas) */
                RastroCaja& c = e.c[e.n++];
                std::memcpy(c.p0, b.p0, sizeof c.p0), std::memcpy(c.p1, b.p1, sizeof c.p1);
                c.radio = b.radio;
            }
            if (e.n > 0) {
                if (R.ej_rastro != R.ej) R.n = 0, R.cab = 0, R.ej_rastro = R.ej; /* primer frame activo de otra ejecución */
                const RastroFrame* u = R.n > 0 ? &R.f[(R.cab + R.n - 1) % RASTRO_MAX] : nullptr;
                bool igual = u != nullptr && u->n == e.n;
                for (int k = 0; igual && k < e.n; k++) igual = std::memcmp(&u->c[k], &e.c[k], sizeof e.c[k]) == 0;
                if (!igual) { /* uno idéntico al anterior (el juego parado) no se apunta otra vez */
                    if (R.n < RASTRO_MAX) R.f[(R.cab + R.n++) % RASTRO_MAX] = e;
                    else R.f[R.cab] = e, R.cab = (R.cab + 1) % RASTRO_MAX;
                }
            }
        }
        R.presente = true, R.curso = l.curso, R.fa = l.fa, R.vel = l.vel, R.g_espera = l.g_espera, R.g_dur = l.g_dur;
    }
    for (int h = 0; h < VISOR_NSLOT; h++)
        if (!visto[h]) g.rastro[h].presente = false, g.rastro[h].n = 0, g.rastro[h].cab = 0;
}

/* Un cierre más para el menú del juego (cabecera, «OCULTAR CON LOS MENÚS DEL JUEGO»): lo leído ahora vale para la imagen k + 2. */
void menu_cierre(const GxMemView* mem, int16_t* valor, int16_t* paso, int16_t* cuenta) {
    *valor = (int16_t)u16_(mem, PAUSA_JUEGO), *paso = (int16_t)u16_(mem, PAUSA_JUEGO + 2), *cuenta = (int16_t)u16_(mem, PAUSA_JUEGO + 6);
    g.menu_k2 = g.menu_k1, g.menu_k1 = g.menu_k0;
    g.menu_k0 = *paso > 0 && *cuenta == 0;
}

void volcar_tsv(const Instantanea& ins) {
    char r[256];
    size_t k = 0;
    r[0] = '\0';
    for (int h = 0; h < VISOR_NSLOT && k + 16 < sizeof r; h++)
        if (g.rastro[h].n > 0) k += (size_t)std::snprintf(r + k, sizeof r - k, "%s%d:%d", k ? "," : "", h, g.rastro[h].n);
    std::fprintf(g.tsv, "%u\t%d\t%d\t%d\t%d\t%d\t%d\t%s\n", (unsigned)ins.f.frame, ins.hay ? 1 : 0, g.menu_k2 ? 1 : 0, ins.p_valor, ins.p_paso,
                 ins.p_cuenta, ins.hay ? ins.f.n : 0, k ? r : "-");
}

/* RKO (13/11/26 19:12) — T7.23 (A): las cajas de los proyectiles (visor_data.h, VisorProy; borrador en build/t723/a/borrador.md), encima de las de
 * los luchadores. Las que golpean a personajes (la 0, la cápsula de barrido de radio pequeño, y desde la 2): con el color
 * «proyectil_golpea» (su a = opacidad del relleno) si el proyectil puede golpear en este frame (VisorProy.golpea: lo que mira
 * fn_8005F910 en el propio proyectil), y del color de su dueño con el relleno de la caja ocupada si no (ya golpeó, aún no se ha
 * encendido o va de vuelta). La 1, la de choque entre proyectiles (fn_8005D39C), solo con el trazo del dueño, más tenue. Un punto en
 * su posición (+0x100). Los de un dueño que no está en GameCfg.chr[] (dueno_hueco = -1), en el gris de los acompañantes. */
void dibujar_proyectiles(Lienzo& L, const VisorExtra& x, const EntrenoOpciones* o) {
    const EoColor& cp = o->proyectil_golpea;
    const ImU32 col_golpea = IM_COL32(cp.r, cp.g, cp.b, 255);
    for (int i = 0; i < x.n_proy; i++) {
        const VisorProy& p = x.proy[i];
        float k_a;
        const ImU32 dueno = color_jugador(o, p.dueno_hueco, &k_a);
        for (int k = 0; k < p.n_cajas; k++) { /* primero la de choque (debajo) */
            const VisorProyCaja& b = p.cajas[k];
            if (b.choque) capsula(L, b.p0, b.p1, std::fabs(b.radio), dueno, 0, por(A_ESFERA_TRAZO / 2, k_a), por(A_BORDE / 2, k_a));
        }
        for (int k = 0; k < p.n_cajas; k++) {
            const VisorProyCaja& b = p.cajas[k];
            if (b.choque) continue;
            if (p.golpea) capsula(L, b.p0, b.p1, std::fabs(b.radio), col_golpea, cp.a, A_CAJA_TRAZO);
            else capsula(L, b.p0, b.p1, std::fabs(b.radio), dueno, por(o->caja_ocupada.a, k_a), por(A_CAJA_TRAZO, k_a), por(A_BORDE, k_a));
        }
        punto(L, p.pos, p.golpea ? col_golpea : dueno);
    }
}

/* RKO (13/11/26 19:25) — T7.23 (B): el rango de agarre (visor_data.h, VisorAgarre; borrador en build/t723/b/borrador.md). El juego no usa cajas:
 * is_throw_connected mide la distancia XZ del hueso 6 del que agarra a los huesos 6 y 3 del rival (≤ rango de la entrada de la tabla
 * +0x54C) y que el rival esté en los ±20° de delante. Se pinta, por luchador con agarre en su tabla: un SECTOR de ±20° y radio = el
 * rango, con vértice en su hueso 6, a ras de suelo (+0x174; los aéreos, a la altura del hueso), y los dos puntos del rival que mide el
 * juego (huesos 6 y 3). Color: «agarre_conecta» si pidiendo el agarre ahora conectaría (la predicción de vd_ag_conecta: distancia,
 * ángulo y estados de los dos), «agarre_rango» si no; solo el trazo, tenue, si el propio luchador no puede agarrar ahora (atacando,
 * recibiendo, sin entrada en su estado), y nada mientras agarra o lo agarran. Con el agarre pedido este frame (+0x7FC), trazo doble.
 * Un poste vertical en la punta del sector (la cámara del combate es baja y el suelo se ve de canto) y una etiqueta corta bajo los pies
 * del dueño: «AGARRA» o el motivo («lejos 12.4/11.2», «ángulo», «no agarrable», «tipo»). Criterio de
 * juego competitivo: lo que se decide antes de pulsar Y es «¿estoy a tiro?»; el sector da la distancia y el ángulo, y el color ya
 * cuenta los estados que no se ven (golpe del rival aún activo, invulnerabilidad a agarres, rival en el aire). */
constexpr int AG_LADOS = 10;                 /* lados del arco de 40° */
constexpr float AG_RAD = 6.2831853f / 65536.f; /* unidades de ángulo del juego → radianes */
constexpr float AG_POSTE = 3.f;              /* alto del poste de la punta (unidades de mundo: por la rodilla; con la cámara cerca, uno más alto
                                               cruzaba el HUD) */
void dibujar_agarres(Lienzo& L, const VisorExtra& x, const VisorFrame& f, const bool* oculto, const EntrenoOpciones* o) {
    const EoColor& cr = o->agarre_rango;
    const EoColor& cc = o->agarre_conecta;
    for (int i = 0; i < x.n_agarre; i++) {
        const VisorAgarre& g = x.agarre[i];
        int li = -1;
        for (int k = 0; k < f.n; k++)
            if (f.l[k].chr == g.chr) li = k;
        if (li < 0 || oculto[li] || g.agarrando || g.agarrado) continue;
        if ((f.l[li].f0 & 0x01000000u) && !o->acompanantes) continue; /* acompañantes, como el resto del visor */
        const bool aereo = g.elegida >= 0 && g.elegida < g.n_entradas && (g.e[g.elegida].flags & 0x100);
        const float R = g.elegida >= 0 ? g.rango : g.rango_suelo;
        if (!(R > 0.f) || !std::isfinite(R)) continue;
        const bool conecta = g.conecta == 1;
        const bool tenue = g.motivo == VISOR_AG_NO_PUEDE || g.motivo == VISOR_AG_SIN_ENTRADA || g.motivo == VISOR_AG_SIN_RIVAL;
        const EoColor& c = conecta ? cc : cr;
        const ImU32 col = IM_COL32(c.r, c.g, c.b, 255);
        const float y = aereo ? g.centro[1] : g.suelo;
        /* el sector en el mundo: delante = (−sen, +cos) del ángulo +0x1B0 en (x, z) */
        ImVec2 pts[AG_LADOS + 2];
        int n = 0;
        bool bien = true;
        auto poner = [&](float px, float pz) {
            const float w[3] = {px, y, pz};
            const Vista v = a_vista(*L.cam, w);
            if (!(v.w >= W_MIN) || !std::isfinite(v.x + v.y)) {
                bien = false;
                return;
            }
            float ex, ey;
            a_efb(*L.cam, v, &ex, &ey);
            pts[n++] = ImVec2(L.x0 + ex * L.kx, L.y0 + ey * L.ky);
        };
        const float th = (float)g.orient * AG_RAD, abre = (float)VISOR_AGARRE_ANG * AG_RAD;
        poner(g.centro[0], g.centro[2]);
        for (int k = 0; k <= AG_LADOS && bien; k++) {
            const float a = th - abre + 2.f * abre * (float)k / (float)AG_LADOS;
            poner(g.centro[0] - R * std::sin(a), g.centro[2] + R * std::cos(a));
        }
        if (!bien || n < 3) continue;
        if (!tenue && c.a > 0) L.dl->AddConvexPolyFilled(pts, n, con_alfa(col, c.a));
        L.dl->AddPolyline(pts, n, IM_COL32(0, 0, 0, tenue ? A_BORDE / 2 : A_BORDE), ImDrawFlags_Closed, L.g_borde);
        L.dl->AddPolyline(pts, n, con_alfa(col, tenue ? 110 : A_CAJA_TRAZO), ImDrawFlags_Closed, g.pedido ? 2.f * L.g_trazo : L.g_trazo);
        if (g.rival_hueco < 0 || tenue) continue;
        /* los dos puntos del rival que mide el juego, a la misma altura */
        const float r6[3] = {g.rival_p6[0], y, g.rival_p6[2]}, r3[3] = {g.rival_p3[0], y, g.rival_p3[2]};
        punto(L, r6, col);
        punto(L, r3, col);
        /* la etiqueta, en la punta del sector */
        ImFont* fuente = ImGui::GetFont();
        if (fuente == nullptr) continue;
        char t[48];
        switch (g.motivo) {
        /* T8.3b (B): los textos, de tx() */
        case VISOR_AG_CONECTA: std::snprintf(t, sizeof t, tx(TextoId::vs_agarra), g.dist, R); break;
        case VISOR_AG_LEJOS: std::snprintf(t, sizeof t, tx(TextoId::vs_lejos), g.dist, R); break;
        case VISOR_AG_ANGULO: std::snprintf(t, sizeof t, tx(TextoId::vs_angulo), (int)std::lround((float)g.ang * 360.f / 65536.f)); break;
        case VISOR_AG_NO_AGARRABLE: std::snprintf(t, sizeof t, "%s", tx(TextoId::vs_no_agarrable)); break;
        case VISOR_AG_TIPO: std::snprintf(t, sizeof t, "%s", tx(aereo ? TextoId::vs_no_aire : TextoId::vs_aire)); break;
        default: t[0] = '\0'; break;
        }
        if (t[0] == '\0') continue;
        /* RKO (13/11/26 19:37) — T7.23 (B): con la cámara baja del combate el sector se ve casi de canto: un poste vertical en la punta (AG_POSTE
         * sobre el suelo) marca dónde acaba el alcance; y la etiqueta va bajo los pies del dueño (en la punta caía junto al rival
         * y parecía suya) */
        {
            const float a = th, tx = g.centro[0] - R * std::sin(a), tz = g.centro[2] + R * std::cos(a);
            const float q0[3] = {tx, y, tz}, q1[3] = {tx, y + AG_POSTE, tz};
            const Vista v0 = a_vista(*L.cam, q0), v1 = a_vista(*L.cam, q1);
            if (v0.w >= W_MIN && v1.w >= W_MIN && std::isfinite(v0.x + v0.y + v1.x + v1.y)) {
                float x0, y0, x1, y1;
                a_efb(*L.cam, v0, &x0, &y0);
                a_efb(*L.cam, v1, &x1, &y1);
                const ImVec2 A(L.x0 + x0 * L.kx, L.y0 + y0 * L.ky), B(L.x0 + x1 * L.kx, L.y0 + y1 * L.ky);
                L.dl->AddLine(A, B, IM_COL32(0, 0, 0, A_BORDE), L.g_borde);
                L.dl->AddLine(A, B, con_alfa(col, A_CAJA_TRAZO), L.g_trazo);
            }
        }
        const float tam = 13.f * L.ui;
        const ImVec2 ancho = fuente->CalcTextSizeA(tam, 1e9f, 0.f, t);
        const ImVec2 pos(std::floor(pts[0].x - ancho.x * 0.5f), std::floor(std::min(pts[0].y + 4.f * L.ui, L.y1 - tam - 2.f * L.ui))); /* dentro de la imagen */
        L.dl->AddText(fuente, tam, ImVec2(pos.x + 1.f, pos.y + 1.f), IM_COL32(0, 0, 0, 200), t);
        L.dl->AddText(fuente, tam, pos, con_alfa(col, 240), t);
    }
}

} // namespace

/* ------------------------------------------------------------------ API (sobre.h) ---- */
extern "C" int vs_activo(unsigned capas) { return (capas & VISOR_CAPA_CAJAS) != 0; }

extern "C" void vs_cierre(const GxTrad* tr, const GxMemView* mem) {
    if (!g.iniciado) iniciar();
    const double t0 = g.medir ? ahora_us() : 0.0;
    /* la pendiente (leída al cerrar la copia anterior) pasa a ser la de esta imagen; en el otro búfer, la de la siguiente */
    g.ver ^= 1;
    Instantanea& ver = g.b[g.ver];
    Instantanea& pend = g.b[g.ver ^ 1];
    visor_leer(&pend.f);
    pend.f.frame += 1; /* visor_leer resta 1 (está hecha para el gancho, antes de la lógica); aquí la lógica de este frame ya corrió */
    pend.hay = true;
    for (int i = 0; i < pend.f.n; i++) {
        const uint32_t modelo = u32_(mem, pend.f.l[i].chr + 0x110);
        pend.oculto[i] = !ok(mem, modelo, 4) || (u32_(mem, modelo) & 3u) != 0;
        leer_apagadas(mem, pend.f.l[i].chr, &pend.off[i]);
    }
    if (pend.f.n > 0) leer_vista(mem, &pend);
    else pend.cobj = 0;
    { /* RKO (13/11/26 19:12) — T7.23 (A): la extensión, solo con las capas nuevas encendidas */
        const EntrenoOpciones* eo = eo_opciones();
        const unsigned que = (eo->proyectiles ? (unsigned)VISOR_EXTRA_PROY : 0u) |
                             (eo->agarres ? (unsigned)VISOR_EXTRA_AGARRE : 0u) /* T7.23 (B) */;
        if (que != 0 && pend.f.n > 0) visor_leer_extra(&pend.x, &pend.f, que), pend.x.frame = pend.f.frame;
        else pend.x.que = 0, pend.x.n_proy = 0, pend.x.n_agarre = 0;
    }
    /* RKO (12/11/26 18:38) — T7.21b (C): la pausa del juego (cabecera, «OCULTAR CON LOS MENÚS DEL JUEGO») */
    menu_cierre(mem, &pend.p_valor, &pend.p_paso, &pend.p_cuenta);
    /* la de esta imagen vale si se leyó en el cierre anterior: el contador de frames lógicos ha avanzado 1 (o 0) desde entonces */
    if (ver.hay && pend.f.frame - ver.f.frame > 1u) ver.hay = false, ver.f.n = 0;
    poner_camara(tr, ver, &g.cam);
    rastro_paso(ver);
    if (g.tsv != nullptr) volcar_tsv(ver);
    if (g.medir) anotar(g.c_cierre, ahora_us() - t0);
}

extern "C" const VisorFrame* vs_instantanea(const VsCamara** cam) {
    if (cam) *cam = &g.cam;
    return &g.b[g.ver].f;
}

extern "C" int vs_proyectar(const float mundo[3], float* px, float* py) {
    if (!g.cam.valida) return 0;
    const Vista v = a_vista(g.cam, mundo);
    if (!(v.w >= W_MIN) || !std::isfinite(v.x + v.y)) return 0;
    a_efb(g.cam, v, px, py);
    return 1;
}

extern "C" void vs_dibujar(const SobreMarco* m) {
    const Instantanea& ins = g.b[g.ver];
    if (!m || !g.cam.valida || !ins.hay || ins.f.n <= 0 || !(m->img_w > 0.f) || !(m->img_h > 0.f)) return;
    /* RKO (12/11/26 18:38) — T7.21b (C): las opciones; con el menú de pausa del juego abierto en esta imagen, nada */
    const EntrenoOpciones* o = eo_opciones();
    if (o->ocultar_con_menus && g.menu_k2) return;
    const double t0 = g.medir ? ahora_us() : 0.0;
    const float relleno = std::clamp(o->relleno_esferas, 0.f, 1.f);
    const int a_esfera = (int)std::lround(relleno * 255.f);
    const int a_apagada = (int)std::lround(relleno * 255.f * (float)A_APAGADA / (float)A_ESFERA);
    const float grosor = std::isfinite(o->grosor) && o->grosor > 0.f ? o->grosor : 1.f;
    Lienzo L;
    L.dl = ImGui::GetBackgroundDrawList();
    L.cam = &g.cam;
    L.x0 = m->img_x, L.y0 = m->img_y, L.kx = m->img_w / 640.f, L.ky = m->img_h / 480.f;
    L.x1 = m->img_x + m->img_w, L.y1 = m->img_y + m->img_h;
    L.ry = std::fabs(g.cam.proy[2] * g.cam.vp[1]) * L.ky;
    L.ax = std::fabs(g.cam.proy[0] * g.cam.vp[0]) * L.kx / L.ry;
    L.ui = m->ui > 0.f ? m->ui : 1.f;
    L.alto = m->img_h;
    L.g_trazo = std::floor(TRAZO * grosor * L.ui + 0.5f);
    if (L.g_trazo < 1.f) L.g_trazo = 1.f;
    L.g_borde = L.g_trazo + 2.f * std::floor(BORDE * L.ui + 0.5f);
    if (L.g_borde < L.g_trazo + 2.f) L.g_borde = L.g_trazo + 2.f;
    if (!(L.ry > 0.f) || !(L.ax > 0.f) || !std::isfinite(L.ry + L.ax)) return;
    L.dl->PushClipRect(ImVec2(m->img_x, m->img_y), ImVec2(m->img_x + m->img_w, m->img_y + m->img_h), true);
    /* los rellenos, sin antialiasing: su borde queda debajo del trazo y cuesta la mitad de vértices */
    const ImDrawListFlags banderas = L.dl->Flags;
    L.dl->Flags &= ~ImDrawListFlags_AntiAliasedFill;
    const VisorFrame& f = ins.f;
    /* ¿se pinta el luchador i? (cabecera, «LUCHADORES QUE NO SE VEN») */
    auto se_pinta = [&](int i) { return PINTAR_OCULTOS || !ins.oculto[i] || f.l[i].n_cajas > 0; };
    /* T7.23 (B): el rango de agarre, a ras de suelo, debajo de todo lo demás */
    if (o->agarres && (ins.x.que & VISOR_EXTRA_AGARRE)) dibujar_agarres(L, ins.x, f, ins.oculto, o); /* T7.23 (B) */
    if (o->esferas_apagadas) {
        for (int i = 0; i < f.n; i++) { /* primero las esferas de todos (las apagadas debajo); encima, las cajas */
            if (!se_pinta(i)) continue;
            const Apagadas& a = ins.off[i];
            for (int k = 0; k < a.n; k++)
                capsula(L, a.e[k].c0, a.e[k].capsula ? a.e[k].c1 : a.e[k].c0, std::fabs(a.e[k].radio), COL_APAGADA, a_apagada, A_APAGADA_TRAZO);
        }
    }
    for (int i = 0; i < f.n; i++) {
        if (!se_pinta(i)) continue;
        const VisorLuchador& l = f.l[i];
        float k_a;
        const ImU32 col = color_jugador(o, l.hueco, &k_a);
        const int a_rel = k_a == 1.f ? a_esfera : por(a_esfera, k_a), a_tr = por(A_ESFERA_TRAZO, k_a), a_bo = por(A_BORDE, k_a);
        for (int k = 0; k < l.n_esferas; k++) {
            const VisorEsfera& e = l.esferas[k];
            capsula(L, e.c0, e.capsula ? e.c1 : e.c0, std::fabs(e.radio), col, a_rel, a_tr, a_bo);
        }
    }
    const EoColor& cg = o->caja_golpea;
    const EoColor& co = o->caja_ocupada;
    const ImU32 col_golpea = IM_COL32(cg.r, cg.g, cg.b, 255), col_ocupada = IM_COL32(co.r, co.g, co.b, 255);
    if (o->rastro && o->rastro_frames > 0) { /* el rastro de los frames activos, debajo de las cajas vivas (cabecera, «EL RASTRO») */
        for (int i = 0; i < f.n; i++) {
            const VisorLuchador& l = f.l[i];
            if (!se_pinta(i) || l.hueco < 0 || l.hueco >= VISOR_NSLOT) continue;
            const Rastro& R = g.rastro[l.hueco];
            if (R.n <= 0) continue;
            /* RASTRO_VIDA: cuánto queda de vida al rastro (1 recién terminado, 0 apagado) */
            const uint32_t ultimo = R.f[(R.cab + R.n - 1) % RASTRO_MAX].frame;
            const uint32_t pasado = f.frame >= ultimo ? f.frame - ultimo : 0;
            if (pasado >= RASTRO_VIDA) continue;
            const float vida = 1.f - (float)pasado / (float)RASTRO_VIDA;
            const RastroFrame* sel[RASTRO_MAX];
            int ns = 0;
            for (int k = 0; k < R.n && ns < o->rastro_frames && ns < RASTRO_MAX; k++) { /* del más nuevo al más viejo */
                const RastroFrame& e = R.f[(R.cab + R.n - 1 - k) % RASTRO_MAX];
                if (e.frame == f.frame && visor2d_golpea(&l)) continue; /* el de esta imagen es la caja viva */
                sel[ns++] = &e;
            }
            for (int j = ns - 1; j >= 0; j--) { /* el más viejo primero: el más nuevo queda encima */
                const float t = ns > 1 ? (float)(ns - 1 - j) / (float)(ns - 1) : 1.f;
                const float k_a = (RASTRO_A_VIEJO + (RASTRO_A_NUEVO - RASTRO_A_VIEJO) * t) * vida;
                for (int k = 0; k < sel[j]->n; k++) {
                    const RastroCaja& c = sel[j]->c[k];
                    capsula(L, c.p0, c.p1, c.radio, col_golpea, por(cg.a, k_a), por(A_CAJA_TRAZO, k_a), por(A_BORDE, k_a));
                }
            }
        }
    }
    for (int i = 0; i < f.n; i++) {
        const VisorLuchador& l = f.l[i];
        const int golpea = visor2d_golpea(&l);
        for (int k = 0; k < l.n_cajas; k++) {
            const VisorCaja& b = l.cajas[k];
            const bool distancia = b.radio < 0.f;
            const bool roja = golpea && !distancia;
            const ImU32 col = roja ? col_golpea : col_ocupada;
            capsula(L, b.p0, b.p1, std::fabs(b.radio), col, distancia ? 0 : roja ? cg.a : co.a, A_CAJA_TRAZO);
            punto(L, b.p1, col);
        }
    }
    if (o->proyectiles && (ins.x.que & VISOR_EXTRA_PROY)) dibujar_proyectiles(L, ins.x, o); /* T7.23 (A) */
    L.dl->Flags = banderas;
    L.dl->PopClipRect();
    if (g.medir) anotar(g.c_dibujar, ahora_us() - t0);
}

/* RKO (12/11/26 18:38) — T7.21b (C): para las pruebas (no está en sobre.h: se declara en la prueba): el rastro del hueco h (cuántos frames
 * guardados y el frame de la instantánea del más nuevo) y si la imagen de la última vs_cierre tiene el menú de pausa del juego */
extern "C" int vs_rastro(int h, uint32_t* frame_nuevo) {
    if (h < 0 || h >= VISOR_NSLOT) return 0;
    const Rastro& R = g.rastro[h];
    if (frame_nuevo != nullptr) *frame_nuevo = R.n > 0 ? R.f[(R.cab + R.n - 1) % RASTRO_MAX].frame : 0;
    return R.n;
}
extern "C" int vs_menu_juego(void) { return g.menu_k2 ? 1 : 0; }

/* RKO (12/11/26 18:52) — T7.21b (C): con la capa de cajas apagada, en cada copia en su lugar (interfaz.cpp): solo el menú del juego */
extern "C" void vs_menu_cierre(const GxMemView* mem) {
    int16_t v, p, c;
    menu_cierre(mem, &v, &p, &c);
}

#if defined(MV_APP)
/* RKO (11/12/26 11:02) — T9.19 (A): SOLO LA APP DE LA VITA (MV_APP; el PC y el banco no lo compilan): EL ANILLO del visor, para pintar cada imagen con SU estado sin
 * que la copia siguiente espere al render (port/src/vita/app_juego.c, con su cerrojo del visor alrededor de todo esto). Se guarda solo lo que lee el
 * dibujo (vs_dibujar y vs_instantanea/vs_proyectar): la instantánea de la imagen (sus n luchadores, sus apagadas, la extensión leída), la cámara, el
 * rastro de los huecos que salen y el menú del juego; el estado entero (g) pasa de 380 KB y no se copia. El hilo del juego, tras vs_cierre de la copia k:
 * vs_anillo_guardar(k % 3). El render, alrededor del dibujo de la imagen n: vs_anillo_poner(n % 3) … vs_anillo_quitar() (cambia esas partes de g por
 * las guardadas y luego las devuelve). */
namespace {
struct Dib {
    Instantanea ins;
    VsCamara cam;
    Rastro rastro[VISOR_NSLOT];
    bool menu_k2;
    uint16_t huecos; /* los huecos cuyo rastro va guardado (bit h) */
};
Dib g_anillo[3], g_vivo;
bool g_puesto;

void ins_copiar(Instantanea& d, const Instantanea& s) {
    const int n = s.f.n > 0 && s.f.n <= VISOR_NSLOT ? s.f.n : 0;
    d.f.frame = s.f.frame, d.f.escena = s.f.escena, d.f.n = s.f.n;
    for (int i = 0; i < n; i++) d.f.l[i] = s.f.l[i], d.off[i] = s.off[i], d.oculto[i] = s.oculto[i];
    d.hay = s.hay, d.cobj = s.cobj, d.persp = s.persp, d.e0 = s.e0, d.e2 = s.e2, d.cobj_calc = s.cobj_calc;
    std::memcpy(d.vista, s.vista, sizeof d.vista), std::memcpy(d.cobj_proy, s.cobj_proy, sizeof d.cobj_proy), std::memcpy(d.cobj_vp, s.cobj_vp, sizeof d.cobj_vp);
    d.p_valor = s.p_valor, d.p_paso = s.p_paso, d.p_cuenta = s.p_cuenta;
    d.x.frame = s.x.frame, d.x.que = s.x.que, d.x.n_proy = s.x.n_proy, d.x.proy_fuera = s.x.proy_fuera, d.x.n_agarre = s.x.n_agarre;
    if (s.x.que) {
        const int np = s.x.n_proy > 0 && s.x.n_proy <= VISOR_MAX_PROY ? s.x.n_proy : 0, na = s.x.n_agarre > 0 && s.x.n_agarre <= VISOR_NSLOT ? s.x.n_agarre : 0;
        for (int i = 0; i < np; i++) d.x.proy[i] = s.x.proy[i];
        for (int i = 0; i < na; i++) d.x.agarre[i] = s.x.agarre[i];
    }
}
uint16_t huecos_de(const Instantanea& s) {
    uint16_t m = 0;
    for (int i = 0; i < s.f.n && i < VISOR_NSLOT; i++)
        if (s.f.l[i].hueco >= 0 && s.f.l[i].hueco < VISOR_NSLOT) m = (uint16_t)(m | 1u << s.f.l[i].hueco);
    return m;
}
/* de g a d (rastro: los huecos de m) */
void sacar(Dib& d, uint16_t m) {
    ins_copiar(d.ins, g.b[g.ver]);
    d.cam = g.cam, d.menu_k2 = g.menu_k2, d.huecos = m;
    for (int h = 0; h < VISOR_NSLOT; h++)
        if (m >> h & 1u) d.rastro[h] = g.rastro[h];
}
/* de d a g */
void meter(const Dib& d) {
    ins_copiar(g.b[g.ver], d.ins);
    g.cam = d.cam, g.menu_k2 = d.menu_k2;
    for (int h = 0; h < VISOR_NSLOT; h++)
        if (d.huecos >> h & 1u) g.rastro[h] = d.rastro[h];
}
} // namespace
extern "C" void vs_anillo_guardar(unsigned i) {
    const Instantanea& v = g.b[g.ver];
    sacar(g_anillo[i % 3u], huecos_de(v));
}
extern "C" void vs_anillo_poner(unsigned i) {
    const Dib& d = g_anillo[i % 3u];
    sacar(g_vivo, (uint16_t)(huecos_de(g.b[g.ver]) | d.huecos)); /* lo vivo que se va a pisar (el rastro: los huecos de los dos) */
    meter(d);
    g_puesto = true;
}
extern "C" void vs_anillo_quitar(void) {
    if (g_puesto) meter(g_vivo), g_puesto = false;
}
#endif
