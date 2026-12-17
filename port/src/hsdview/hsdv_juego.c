/* RKO (05/11/26 14:44) — T7.13 (A): hsdview, lo que toca el C del juego (hsdv_interno.h). Corre entero en el hilo principal del
 * juego (DefaultThread, una corrutina con la pila en la RAM de consola), como el `main` del DOL.
 *
 * Inicialización: la de main (src/game/m_main.c) hasta el bucle de escenas, línea a línea y en el mismo orden (lo que el port ya
 * hace en cada escenario: montones, HSD, GObj, FPACK/FDB, sonido, VM, listas de modelos y de huesos, partida guardada, menús), y
 * después lo que GAME_Main (src/game/m_game.c) hace antes de su bucle, salvo el menú (seq_init_choice): la cámara 2D del frame
 * (fn_80011C64, la usa la capa de depuración de fn_80011A58), el retrace del mando (fn_80011A18) y el fundido. No se pasa por
 * SCENE_BOOT (vídeos) ni por ningún guion.
 *
 * La escena es la de los modelos del juego, por el mismo camino de dibujo (así los materiales, el TEV, el toon y la niebla son los
 * suyos, no llamadas a mano):
 *   - luces: el GObj de luces de los menús (fn_800A0728: LObj del descriptor lbl_8020DC28, gx_link 0, dibujo fn_8006BBF0);
 *   - cámara: un GObj de cámara como el de la escena (fn_8009F92C) con un CObj en perspectiva como fn_8009F9E0 (25°, aspecto 1,27,
 *     cerca 0,1, lejos 32768), dibujo fn_80064120 (HSD_CObjSetCurrent, los gx_link de su máscara en 3 pasadas, orden Z…), y la
 *     máscara 0x21 de la cámara de los menús (gx_link 0, las luces, y 5, los modelos);
 *   - modelo: fn_8006C0E8 (LoadObj del .dat y su .jcv, HSD_JObjLoadJoint, GameModel con sus huecos de animación) y su GObj como lo
 *     crean los guiones (seq2A_model_gobj de seq12.c: clasificador 0x8000, p_link 0x1E, el JObj como objeto de HSD y el modelo como
 *     datos de usuario con fn_80064BD8), dibujado por fn_80064C0C en el gx_link 5. Los personajes (chr/) se «muestran» como en los
 *     guiones (fn_800A0434: el TEV recompilado con el sombreado toon de lbl_80276990); el resto, sin toon (fn_800A0498).
 * El paquete se abre con FPACK_OpenHead (solo la cabecera; cada fichero se lee del disco al cargarlo, como hacen los guiones con
 * 0x0E/0x10) y se cierra al acabar de cargar. Para un personaje se abre además su paquete de movimientos (…1000.fpk), por si el
 * .mot no va en el del modelo (en G4NJDA va ahí; SCON4 lo trae también en …0000.fpk).
 *
 * Animación: el reproductor de movimientos del juego (model2.c): fn_8006EBCC (un reproductor y una tabla), la tabla .mot de
 * LoadObj (OBJ_MOT) en su ranura 0, fn_8006EA3C para poner el movimiento, handle_mot_flags para avanzar y fn_80065CA4 (lo que
 * hace chr_upd.c con el modelo de cada personaje) para pasar los huecos a las matrices de los JObj. La tabla de un personaje tiene
 * 504 huecos y solo unos pocos llenos: las animaciones de hsdview son los movimientos no vacíos, en orden. En reposo no se llama a
 * nada de eso: el JObj calcula su matriz de reposo (el SRT del descriptor guardado en cada hueco por fn_800660C8). Sin .mot (efectos,
 * escenarios), las animaciones de HSD del propio .dat (animar_hsd).
 *
 * Cámara: órbita (giro, inclinación, distancia) alrededor del centro de la caja de las posiciones de mundo de los JObj (traslación
 * de su matriz, +0x50/+0x60/+0x70, con HSD_JObjSetupMatrixSub si está sucia), calculada al cargar el modelo en reposo; distancia 0
 * = encuadre automático (la caja entera dentro del campo vertical de 25°). Senos y cosenos de la MSL del port (msl_sinf/cosf): la
 * misma FIFO en cualquier plataforma (ADR 005).
 * Nada de esto escribe fuera de la RAM de consola ni sabe nada del host. */
#include <stdio.h>
#include <string.h>

#include "game/game.h"
#include "game/gobj.h"
#include "game/model.h"
#include "game/obj.h"
#include "game/slib.h"
#include "scon4/cave.h"
#include "sysdolphin/jobj.h"

#include "hsdv_interno.h"

EXTERN_C_BEGIN
/* m_game.c (GAME_Main) */
void fn_800122B0(int level);
void DoNothingEnterLoop(void);
void fn_80086ABC(u16 ntex, u32 flags);
void fn_80014740(int mode);
void fn_80011C64(int x);
void fn_80011A18(void);
void fn_80099FA8(int x);
void fn_80099F94(int x);                      /* modo del fundido (fade.c) */
s32 fn_800CC500(void);
u8 HSD_PadGetRawQueueCount(void);
void handle_controller_inputs(void);
void TsksExec(int from, int to);
void wP_RunObjectFrameFunctions(void);
u8 Debug_PadPollRawQueueCount(void);
u8 fn_80011608(int unused);
void fn_80011884(void);
void fn_80011804(void);
void TskSendMsg(int msg);
void fn_801078D8(void);
extern gs32 lbl_80277078;
/* escena */
void fn_800A0728(void);                       /* GObj de las luces de los menús (code_8009a044.c) */
void fn_800A0434(void* gobj);                 /* «mostrar»: TEV con toon */
void fn_800A0498(void* gobj);                 /* sin toon */
void fn_80064120(void* gobj, int pass);       /* dibujo de una cámara de escena (scene_draw.c) */
void fn_80064C0C(void* gobj, int pass);       /* dibujo del GObj de un modelo */
void fn_80064BD8(void* gobj, u32 model);      /* el modelo como datos de usuario de su GObj */
void fn_801D8E70(HSD_GObj* gobj, u8 kind, void* obj);
void fn_801D86B8(HSD_GObj* gobj, void* cb, u8 priority);
void fn_801D8520(HSD_GObj* gobj, void* cb, u8 gx_link, u8 priority);
extern u8 lbl_80277AC1;                       /* tipo de objeto de HSD: JObj */
extern u8 lbl_80277AC3;                       /* tipo de objeto de HSD: CObj */
extern u8 lbl_80277AC2;                       /* tipo de objeto de HSD: LObj */
void* fn_8006BC98(char* path, s32 idx, u32 types); /* luz idx de la escena de un .dat (model1.c) */
void fn_8006BBF0(void* gobj, int pass);       /* dibujo del GObj de luces */
void* HSD_CObjAlloc(void);
void HSD_CObjSetFlags(void* c, u32 f);
void HSD_CObjSetProjectionType(void* c, s32 t);
void HSD_CObjSetViewportfx4(void* c, f32 l, f32 r, f32 t, f32 b);
void HSD_CObjSetScissorx4(void* c, u16 l, u16 r, u16 t, u16 b);
void HSD_CObjSetEyePosition(void* c, const void* v);
void HSD_CObjSetInterest(void* c, const void* v);
void HSD_CObjSetRoll(void* c, f32 roll);
void HSD_CObjSetNear(void* c, f32 v);
void HSD_CObjSetFar(void* c, f32 v);
void HSD_CObjSetOrtho(void* c, f32 t, f32 b, f32 l, f32 r);
void HSD_CObjSetPerspective(void* c, f32 fov, f32 aspect);
/* modelos */
GameModel* fn_8006C0E8(char* path, int idx, u32 flags);
void fn_8006C028(GameModel* m);               /* borrar el modelo con su GObj (model1.c) */
void HSD_JObjSetupMatrixSub(HSD_JObj* jobj);
void fn_80065CA4(u8* m);                      /* huecos → matrices de los JObj (model_pos.c) */
/* movimientos (model2.c) */
void fn_8006EB98(MotPlayer* p);
s32 fn_8006EA3C(MotPlayer* p, s32 n, f32 blend);
s32 handle_mot_flags(MotPlayer* p);
u32 fn_8006E10C(u8* tbl, s32 n);              /* el movimiento n de la tabla (0 = hueco vacío) */
/* animaciones de HSD de un modelo (scene_draw.c) */
s32 fn_80063F08(void* model, s32 anim, s32 x);
s32 fn_80063E0C(void* m, gf32* start, gf32* end);
void fn_80063EE4(void* m, f32 frame);
void HSD_JObjAnimAll(HSD_JObj* jobj);
typedef struct DISC_STRUCT HsdvSlotParams {
    f32 v[16];
} HsdvSlotParams;
extern HsdvSlotParams lbl_8020A3CC;           /* parámetros por defecto de un hueco (obj0.c) */
/* MSL del port (port/src/os/msl_math.c) */
f32 msl_sinf(f32 x);
f32 msl_cosf(f32 x);
EXTERN_C_END

#define HSDV_GX_LUCES 0   /* gx_link de las luces de los menús */
#define HSDV_GX_MODELO 5  /* gx_link de los modelos (el de la máscara 0x21 de la cámara de los menús) */
#define HSDV_FOV 25.0f    /* la cámara de escena de fn_8009F9E0 */
#define HSDV_ASPECTO 1.27f
#define HSDV_PI 3.14159265f

/* ---- inicialización ---- */
static void iniciar_main(void) {
    /* src/game/m_main.c, de CheckHotReset a lbl_8022342C.unk5C = 0 (el bucle de escenas no) */
    CheckHotReset();
    OS_VI_DVD_Init();
    Pad_Init();
    init_heap(0xE4B000);
    HSD_GX_Init();
    seed_random(OSGetTick());
    SomethingDisplay();
    MATH_Init();
    fn_80014D2C();
    fn_8000F714(0);
    fn_8000EAA4(0, 0);
    FPACK_Init(0x1C);
    fn_80010A1C(200);
    fn_80010E9C(0x30);
    SOUND_Init(1, 100, 100, 0);
    SEQ_InitWork00(200);
    fn_8006C538();
    fn_800680E0(lbl_80228F28, 8);
    GAME_InitSave(lbl_802231E8);
    fn_8000B0EC((void*)&lbl_802233A8);
    InitUnused(0);
    fn_8003FFE0(0x18, 0x16, 0x1E);
    fn_800CE7BC(0x13);
    lbl_802233A8.unk0 = 0;
    lbl_802233A8.unk24 = 0;
    lbl_802233A8.unk26 = 0;
    lbl_802233A8.unkC = 1;
    lbl_802233A8.unkE = 1;
    fn_8000CF20(0);
    if (SCON4()) {
        scon4_c2_unlock_everything_v2_1();
    }
    menu_values_init(0);
    fn_8002B9E0();
    menu_values_init(1);
    lbl_8022342C.scene = SCENE_BOOT;
    fn_8009B4C8();
    fn_800D686C();
    fn_80034768();
    lbl_8022342C.unk5C = 0;
}

static void iniciar_escena_juego(void) {
    /* SCENE_BOOT del bucle de main sin los vídeos ni sus dos frames: sin esto, el fundido del arranque (fade_background_task)
     * sigue pintando cada frame, a pantalla completa, la copia del EFB de la pantalla de carga de m_boot.c */
    fn_80099F94(0);
    lbl_802261D8.flags |= 0x200;
    /* GAME_Main antes de su bucle (m_game.c), sin el menú */
    fn_800122B0(0);
    DoNothingEnterLoop();
    fn_80086ABC(0x100, 0);
    fn_80014740(1);
    fn_80011C64(0);
    fn_80011A18();
    fn_80099FA8(0);
    lbl_8022342C.result = 0;
    lbl_8022342C.unk50 = 0;
}

static void* cobj;  /* la cámara de hsdview */

static void iniciar_camara(void) {
    HSD_GObj* g;
    gf32 v[3];

    /* el CObj de la escena (fn_8009F9E0) */
    cobj = HSD_CObjAlloc();
    HSD_CObjSetFlags(cobj, 0);
    HSD_CObjSetProjectionType(cobj, 1);
    HSD_CObjSetViewportfx4(cobj, 0.0f, 640.0f, 0.0f, 480.0f);
    HSD_CObjSetScissorx4(cobj, 0, 640, 0, 480);
    v[0].v = 0.0f, v[1].v = 15.0f, v[2].v = 30.0f;
    HSD_CObjSetEyePosition(cobj, (void*)v);
    v[2].v = 0.0f;
    HSD_CObjSetInterest(cobj, (void*)v);
    HSD_CObjSetRoll(cobj, 0.0f);
    HSD_CObjSetNear(cobj, 0.1f);
    HSD_CObjSetFar(cobj, 32768.0f);
    HSD_CObjSetOrtho(cobj, 0.0f, 480.0f, 0.0f, 640.0f);
    HSD_CObjSetPerspective(cobj, HSDV_FOV, HSDV_ASPECTO);
    /* su GObj (fn_8009F92C, sin proceso ni datos) */
    g = fn_801D7D88(0, 0, 0x80);
    fn_801D8E70(g, lbl_80277AC3, cobj);
    fn_801D86B8(g, GFNP(fn_80064120), 0x1E);
    g->gxlink_prios = (1u << HSDV_GX_LUCES) | (1u << HSDV_GX_MODELO);
}

/* RKO (05/11/26 16:12) — T7.13 (A, 2.º encargo): la luz ambiental de los combates. Sin ella, la sombra de los personajes sale NEGRA:
 * las luces de los menús (lbl_8020DC28) traen una ambiental sin el bit de difusa (flags 0), que HSD_LObjSetupInit no toma como
 * ambiente activo, y el registro de ambiente del canal 0 (XF 0x100A, ambiente del material × la ambiental activa) queda a
 * 0x000000FF: el toon lleva a negro todo lo que la luz infinita no ilumina. En un combate real del port (el .dff de T7.10,
 * build/t710/a1/volcados/g4_combate.dff, el mismo dibujo de Naruto) vale 0x2B2B2CFF = el ambiente del material (0x7F) × 0x565658,
 * que es la luz 0 (ambiental con difusa, flags 0x4) de la escena del escenario de ese combate, stg/008/0000.dat: en combate, los
 * personajes toman la ambiental del escenario (cada escenario trae la suya: 001 0x9D99A0, 008 0x565658, 010 blanca…). hsdview usa
 * la del 008, la del combate de referencia, cargada como la carga el juego (fn_8006BC98: la luz 0 de la escena del .dat; sus luces
 * no ambientales las oculta el propio juego) en un GObj de luces como el de los menús (fn_800A0728), en el gx_link 0. La infinita
 * blanca sigue siendo la de los menús. */
static void iniciar_luz_ambiental(void) {
    int pk = FPACK_OpenHead((char*)"fpack/stg/0080000.fpk", 1);
    void* l;
    HSD_GObj* g;

    if (pk == 0) return;
    l = fn_8006BC98((char*)"stg/008/0000.dat", 0, 0);
    FPACK_Close(pk);
    if (l == NULL) return;
    g = fn_801D7D88(0x6000, 0xA, 0x80);
    fn_801D8E70(g, lbl_80277AC2, l);
    fn_801D8520(g, GFNP(fn_8006BBF0), HSDV_GX_LUCES, 0x80);
}

int hsdvj_iniciar(void) {
    iniciar_main();
    iniciar_escena_juego();
    fn_800A0728();
    iniciar_luz_ambiental();
    iniciar_camara();
    return 0;
}

/* ---- el modelo ---- */
static const HsdvModelo* entrada; /* la del catálogo que está cargada */
static GameModel* modelo;
static ObjEntry* obj_dat;
static ObjEntry* obj_mot;
static MotPlayer* player;
static s32 mot_primero, mot_num;
static s16 mot_idx[1024]; /* movimientos no vacíos de la tabla (la de un personaje tiene 504 huecos y pocos llenos) */
static f32 vel0;          /* velocidad por defecto del reproductor (1/60: frames del .mot en segundos) */
static int anim_puesta = -1;
/* RKO (05/11/26 17:03) — T7.13 (R): radio 10 (el mínimo de caja()) hasta el primer modelo: con 0, si el primero no carga (o se pide -1), el
 * encuadre automático ponía el ojo EN el centro (distancia 0) y la vista de la cámara salía con NaN (36 en el .dff de --modelo 99) */
static f32 centro[3], radio = 10.0f;

/* caja de las posiciones de mundo de los JObj del árbol (padres antes que hijos: HSD_JObjSetupMatrixSub lo pide) */
static void caja(HSD_JObj* raiz) {
    HSD_JObj* pila[256];
    int n = 0, hay = 0;
    f32 lo[3] = {0, 0, 0}, hi[3] = {0, 0, 0};

    if (raiz) pila[n++] = raiz;
    while (n > 0) {
        HSD_JObj* j = pila[--n];
        f32 p[3];
        int k;

        if (!(j->flags & 0x800000u) && (j->flags & 0x40u)) HSD_JObjSetupMatrixSub(j);
        p[0] = j->mtx[3], p[1] = j->mtx[7], p[2] = j->mtx[11];
        for (k = 0; k < 3; k++) {
            if (!hay || p[k] < lo[k]) lo[k] = p[k];
            if (!hay || p[k] > hi[k]) hi[k] = p[k];
        }
        hay = 1;
        if (j->next && n < 256) pila[n++] = DP(HSD_JObj, j->next);
        if (j->child && n < 256) pila[n++] = DP(HSD_JObj, j->child);
    }
    radio = 0.0f;
    for (int k = 0; k < 3; k++) {
        f32 h = (hi[k] - lo[k]) * 0.5f;

        centro[k] = lo[k] + h;
        if (h > radio) radio = h;
    }
    /* la caja es de articulaciones, no de vértices: margen; y un mínimo para los .dat de un solo JObj (escenarios) */
    radio = radio * 1.3f;
    if (radio < 10.0f) radio = 10.0f;
}

static int abrir_paquete(const char* fpk) {
    return FPACK_OpenHead((char*)fpk, 1);
}

int hsdvj_cargar(const HsdvModelo* e, char* err, size_t cap) {
    char ruta[128], mov[128];
    int pk, pk2 = 0;
    int chr = strncmp(e->dat, "chr/", 4) == 0;

    hsdvj_liberar();
    entrada = e;
    pk = abrir_paquete(e->fpk);
    if (pk == 0) {
        snprintf(err, cap, "no se puede abrir %s", e->fpk);
        return -1;
    }
    snprintf(ruta, sizeof ruta, "%s", e->dat);
    modelo = fn_8006C0E8(ruta, e->indice, 0);
    if (modelo == NULL) {
        FPACK_Close(pk);
        snprintf(err, cap, "LoadObj/fn_8006C0E8 no carga el modelo %d de %s (%s)", e->indice, e->dat, e->fpk);
        return -1;
    }
    obj_dat = DP(ObjEntry, modelo->obj);
    /* movimientos: el .mot con el mismo nombre que el .dat (chr/xxx/0000.mot), en el paquete del modelo o en el …1000.fpk */
    if (chr) {
        size_t l = strlen(e->fpk);

        if (l > 8 && strcmp(e->fpk + l - 8, "0000.fpk") == 0) {
            snprintf(mov, sizeof mov, "%.*s1000.fpk", (int)(l - 8), e->fpk);
            if (F_GetLength(mov) != 0) pk2 = abrir_paquete(mov);
        }
        snprintf(ruta, sizeof ruta, "%s", e->dat);
        strmfe(mov, ruta, (char*)".mot"); /* LoadObj cambia la extensión él solo; antes, ver si existe */
        if (F_GetLength(mov) != 0) obj_mot = LoadObj(ruta, OBJ_MOT);
    }
    if (pk2) FPACK_Close(pk2);
    FPACK_Close(pk);
    /* su GObj, como seq2A_model_gobj (seq12.c) */
    modelo->unk30 = GADDR(fn_801D7D88(0x8000, 0x1E, 0));
    fn_801D8E70(DP(HSD_GObj, modelo->unk30), lbl_80277AC1, DP(void, modelo->jobj));
    fn_80064BD8(DP(void, modelo->unk30), GADDR(modelo));
    fn_801D8520(DP(HSD_GObj, modelo->unk30), GFNP(fn_80064C0C), HSDV_GX_MODELO, 0x80);
    /* «mostrar» y «con luces» como seq46_models (seq6.c), que es como los guiones ponen un personaje en escena: en los luchadores,
     *  - el bit 0x40000: el pase de contorno de fn_80064568 (la cadena de DObj del hueco 2 es la carcasa del contorno: se dibuja
     *    solo en ese pase, de un color plano, y se oculta en el normal);
     *  - el bit 0x800 con m+0x110 = 1: el primer DObj del hueco 1 es la silueta que proyecta la sombra (sin textura, se dibuja
     *    solo en el render de las sombras, fn_80070DF8 → HSD_ShadowRender); fn_80064568 lo deja oculto en el pase normal
     *    (fn_800643A0). Sin él, esa silueta se pintaba con su material negro encima del cuerpo: las «manchas negras» de las
     *    zonas de sombra que vio el usuario (2.º encargo de T7.13). hsdview no crea las HSD_Shadow del modelo (los guiones las
     *    crean con la LObj del escenario de combate, fn_80070EA0): sin sombra en el suelo, que tampoco hay;
     *  - el TEV recompilado con el toon (fn_800A0434).
     * El resto (escenarios, efectos) sin toon (fn_800A0498), como un modelo de guion sin «mostrar». */
    if (chr) {
        size_t l = strlen(e->dat);

        /* solo el luchador (chr/xxx/0000.dat) trae la carcasa del contorno en el hueco 2 y la silueta de la sombra en el 1; en
         * los demás .dat de chr/ (efectos, la carta del TEV) esos huecos son otra cosa y los bits los dejaban sin dibujar */
        if (l >= 9 && strcmp(e->dat + l - 9, "/0000.dat") == 0) {
            modelo->unk0 |= 0x40000 | 0x800;
            modelo->unk110 = 1;
        }
        fn_800A0434(DP(void, modelo->unk30));
    } else {
        fn_800A0498(DP(void, modelo->unk30));
    }
    /* reproductor de movimientos */
    if (obj_mot && obj_mot->mot && modelo->nslots > 0) {
        u8* tbl = DP(u8, obj_mot->mot);

        player = fn_8006EBCC(modelo, 1, 1, 0);
        if (player) {
            s32 i, n = ((gs16*)(tbl + 6))->v;

            DP(gu32, player->anims)[0].v = GADDR(tbl);
            mot_primero = ((gs16*)(tbl + 4))->v;
            for (i = 0, mot_num = 0; i < n && mot_num < 1024; i++)
                if (fn_8006E10C(tbl, mot_primero + i) != 0) mot_idx[mot_num++] = (s16)i;
            vel0 = player->speed;
        }
    }
    anim_puesta = -1;
    caja(DP(HSD_JObj, modelo->jobj));
    return 0;
}

void hsdvj_liberar(void) {
    if (player) fn_8006EB98(player);
    player = NULL;
    mot_primero = mot_num = 0;
    anim_puesta = -1;
    if (modelo) fn_8006C028(modelo);
    modelo = NULL;
    if (obj_mot) DeleteObj(obj_mot);
    obj_mot = NULL;
    if (obj_dat) DeleteObj(obj_dat);
    obj_dat = NULL;
}

/* animaciones de HSD del propio .dat (sin .mot): el juego de animaciones del descriptor del modelo en la escena (GameModel +0x24:
 * listas nulas de articulaciones +4, materiales +8 y formas +0xC; la primera que exista manda, como fn_80064098, que sin listas
 * devuelve basura: por eso se cuentan aquí) */
static s32 hsd_num(void) {
    u8* set = DP(u8, modelo->desc);
    int k;

    if (!set) return 0;
    for (k = 1; k <= 3; k++) {
        gu32* p = DP(gu32, ((gu32*)(set + 4 * k))->v);
        s32 n = 0;

        if (!p) continue;
        while (p[n].v != 0) n++;
        return n;
    }
    return 0;
}

int hsdvj_num_animaciones(void) { return player ? mot_num : modelo ? hsd_num() : 0; }

/* vuelta al reposo con el reproductor: los parámetros por defecto en cada hueco (como fn_8006F16C, sin tocar sus enlaces ni su
 * matriz de reposo) y las matrices de los JObj recalculadas */
static void reposo(void) {
    s32 i;

    for (i = 0; i < modelo->nslots; i++) {
        ModelSlot* s = &DP(ModelSlot, modelo->slots)[i];
        int k;

        for (k = 0; k < 16; k++) s->params[k] = lbl_8020A3CC.v[k];
        s->flags |= 0x1C0;
    }
    fn_80065CA4((u8*)modelo);
}

/* con el reproductor de movimientos (.mot) */
static int animar_mot(int animacion, float velocidad, int paso, float* frame, float* fin) {
    if (animacion < 0 || animacion >= mot_num) animacion = -1;
    if (animacion != anim_puesta) {
        int estaba = anim_puesta >= 0;

        anim_puesta = animacion;
        if (animacion >= 0) {
            if (fn_8006EA3C(player, mot_primero + mot_idx[animacion], 0.0f) < 0) anim_puesta = -1; /* no debería */
            else player->flags |= 8;                                                     /* en bucle */
        }
        if (anim_puesta < 0 && estaba) reposo();
        if (anim_puesta >= 0) {
            /* el frame 0 tal cual: handle_mot_flags suma la velocidad antes de evaluar; empezar en -velocidad */
            player->speed = vel0;
            player->frame = 0.0f - vel0;
            handle_mot_flags(player);
            fn_80065CA4((u8*)modelo);
        }
    } else if (anim_puesta >= 0 && (velocidad != 0.0f || paso)) {
        player->speed = velocidad != 0.0f ? vel0 * velocidad : vel0;
        handle_mot_flags(player);
        fn_80065CA4((u8*)modelo);
    }
    if (anim_puesta >= 0 && player->unk1C != 0) {
        *frame = player->frame / vel0;
        *fin = ((gf32*)(DP(u8, player->unk1C) + 0xC))->v / vel0;
    }
    return anim_puesta;
}

/* con las animaciones de HSD del .dat: fn_80063F08 (HSD_JObjAddAnimAll + HSD_JObjReqAnimAll en el frame 0) y, por frame,
 * HSD_JObjAnimAll (un frame de AObj por llamada: la velocidad solo distingue parada de en marcha) y, al pasar del final, otra vez
 * desde 0 (fn_80063EE4). Volver al reposo = volver a cargar el modelo (HSD no tiene «quitar la animación y reponer el
 * descriptor» en una llamada). */
static f32 hsd_frame, hsd_fin;
static int animar_hsd(int animacion, float velocidad, int paso, float* frame, float* fin) {
    if (animacion < 0 || animacion >= hsd_num()) animacion = -1;
    if (animacion != anim_puesta) {
        if (anim_puesta >= 0) {
            char err[128];
            const HsdvModelo* e = entrada;

            if (hsdvj_cargar(e, err, sizeof err) != 0) return -1; /* no debería: ya cargó una vez */
        }
        anim_puesta = animacion;
        if (animacion >= 0) {
            gf32 a, b;

            if (fn_80063F08((void*)modelo, animacion, 0) == 0) {
                anim_puesta = -1;
            } else {
                hsd_frame = 0.0f;
                hsd_fin = fn_80063E0C((void*)modelo, &a, &b) == 0 ? b.v : 0.0f;
                HSD_JObjAnimAll(DP(HSD_JObj, modelo->jobj));
            }
        }
    } else if (anim_puesta >= 0 && (velocidad != 0.0f || paso)) {
        hsd_frame = hsd_frame + 1.0f;
        if (hsd_fin > 0.0f && hsd_frame >= hsd_fin) {
            hsd_frame = 0.0f;
            fn_80063EE4((void*)modelo, 0.0f);
        }
        HSD_JObjAnimAll(DP(HSD_JObj, modelo->jobj));
    }
    if (anim_puesta >= 0) *frame = hsd_frame, *fin = hsd_fin;
    return anim_puesta;
}

int hsdvj_animar(int animacion, float velocidad, int paso, float* frame, float* fin) {
    *frame = *fin = 0.0f;
    if (!modelo) return -1;
    if (player) return animar_mot(animacion, velocidad, paso, frame, fin);
    return animar_hsd(animacion, velocidad, paso, frame, fin);
}

void hsdvj_camara(float giro, float inclinacion, float distancia) {
    gf32 eye[3], at[3];
    f32 d = distancia, g = giro * (HSDV_PI / 180.0f), i = inclinacion * (HSDV_PI / 180.0f);
    f32 ci = msl_cosf(i);

    if (!cobj) return;
    if (d <= 0.0f) {
        /* el radio entero dentro de la mitad del campo vertical (tan 12,5° ≈ 0,2217) y algo de margen */
        d = radio / 0.2217f * 1.1f;
    }
    at[0].v = centro[0], at[1].v = centro[1], at[2].v = centro[2];
    eye[0].v = centro[0] + d * ci * msl_sinf(g);
    eye[1].v = centro[1] + d * msl_sinf(i);
    eye[2].v = centro[2] + d * ci * msl_cosf(g);
    HSD_CObjSetEyePosition(cobj, (void*)eye);
    HSD_CObjSetInterest(cobj, (void*)at);
    if (d * 2.0f + radio > 30000.0f) HSD_CObjSetFar(cobj, d * 2.0f + radio);
}

void hsdvj_frame(void) {
    /* el cuerpo del bucle de GAME_Main (m_game.c), tal cual */
    if (fn_800CC500() == 0) {
        for (lbl_8022342C.padQueue = HSD_PadGetRawQueueCount(); lbl_8022342C.padQueue > 0; lbl_8022342C.padQueue--) {
            handle_controller_inputs();
            TsksExec(0, 5);
            wP_RunObjectFrameFunctions();
            TsksExec(5, 0x19);
        }
    }
    Debug_PadPollRawQueueCount();
    fn_80011608(0);
    fn_80011884();
    lbl_8022342C.padQueue = 0;
    handle_controller_inputs();
    TsksExec(0, 5);
    wP_RunObjectFrameFunctions();
    TsksExec(5, 0x19);
    fn_80011804();
    TskSendMsg(8);
    fn_801078D8();
    lbl_80277078.v = 0;
}
