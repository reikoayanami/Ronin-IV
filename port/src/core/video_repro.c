/* RKO (23/11/26 14:00) — T8.22 (D): `scon4-core video reproductor ISO`, la prueba de extremo a extremo del REPRODUCTOR del juego en el C del port:
 * game/HVQM4PlayerEx.c (abrir fn_800CAC08, el hilo decodificador fn_800CB120 con sus colas, el ritmo fn_800CBCF8 con VIGetNextField) y el
 * anillo de DVD de game/movie_sub_HVQM.c (fn_800CD708…, sobre port/src/os/dvd.c), sobre los hilos, las alarmas, el VI y la AI DMA del SO
 * emulado (nada de hilos ni relojes del host). Comprueba:
 *   - los fotogramas MOSTRADOS, en orden, frente a build/hvqm4_ref/fotogramas.tsv (sha1 y FNV-1a de Y/U/V; los 5670 con los cuatro vídeos);
 *   - las tramas de audio que llegan a la cola de PCM, en el orden en que las saca el callback de AI DMA, frente a build/hvqm4_ref/audio.tsv;
 *   - el calendario de campos de VI frente a Dolphin (build/dolphin_video/vid_t1.txt, resumido con build/t822/d/py/cal_dolphin.py): campos
 *     desde la 1.ª lectura del anillo hasta el 1.er fotograma mostrado, los intervalos entre fotogramas y la paridad del retraceCount en que
 *     se muestran (lo que decide VIGetNextField: el pendiente de T8.19).
 * RKO (23/11/26 18:45) — T8.23 (B): YA NO HACE DE LLAMADOR: usa las funciones reales de game/movie_sub_HVQM.c (las 17 de T8.23) como el
 * juego. Lo que hace la herramienta (y nada más):
 *   - el hilo B de h4m_play (fn_800CC2E8, prioridad 15) es el hilo principal de la herramienta: un paso de la máquina real fn_800CC344 por
 *     campo (0 montar fn_800CD17C → 1 abrir h4m_load_(nombre, movie) → 2 reproduciendo → 3 parar fn_800CCDB0 → 4 liberar fn_800CD0AC → −1),
 *     sobre GameState+0x4C como el juego;
 *   - el hilo A de h4m_play (fn_800CC1B8, prioridad 14) se reduce a lo suyo del vídeo: con +0x4C == 2, fn_800CCD50 (arranca el
 *     decodificador) y, si fn_800CCD04() == 0, +0x4C + 1; un VIWaitForRetrace por vuelta. Sin mando, sin tareas del juego, sin mensajes del
 *     disco (fn_800CC298; la unidad del port no falla) y sin START (fn_800CC43C: la herramienta no tiene mando);
 *   - --uno: a los 30 fotogramas mostrados, fn_800CA904 (parar el reproductor) desde el hilo A, como antes;
 *   - la memoria del juego que usan: el pool de SLIB (lbl_80222BA8, M_Init en 0x80800000-0x81700000: el decodificador reserva con
 *     fn_800CC6E8 = F_LoadMalloc desde fn_800CD17C) y las listas de tareas (fn_80014D2C; la tarea de la imagen, fn_800CC714, no se ejecuta:
 *     sin TsksExec no se pinta nada; fn_800CCDB0 la acaba con TskSendMsg/TskExecFunc);
 *   - lo que mira, por el gancho del bloque A (gos_video_hook de os/pad.c, el de la columna SCON4_PAD_VIDEO; solo lee la RAM de consola):
 *     tipo 0 (fn_800CCC20 acaba de poner un fotograma en las teselas de +0x288) → se deshacen las teselas I8/IA8 de fn_800C9DCC a Y, U y V
 *     y se compara con la fila (fichero, +0x44 − 1); tipo 1 (fn_800CC97C entrega un búfer de AI DMA) → si el nodo de PCM en curso (+0x26C)
 *     es nuevo (otro nodo o +0x268 que retrocede: todas las tramas pasan de 960 B, así que como mucho uno nuevo por callback), su trama entera
 *     (buf/bytes del nodo, sin el volumen) frente a audio.tsv. El calendario, en el retrace (+0x44 que sube), igual que antes.
 *   La AI DMA virtual existe solo con el sonido encendido (os/ai.c): la herramienta lo enciende (gos_sonido_fijar) sin salida del host.
 *   Busy ticks 1024, como scon4-core al jugar. Para la ctest y los que la llaman nada cambia: mismas opciones, salida y códigos.
 * Uso: scon4-core video reproductor ISO [--ref TSV] [--audio TSV] [--fichero Tomy|opening|ending|8ing]… [--uno] [-v]
 *   por defecto los cuatro, en el orden de la consola (Tomy, 8ing, opening; luego ending, que en el juego es el final de la historia)
 *   --uno   la prueba ctest: los 30 primeros fotogramas de Tomy (su 1.er GOP y el principio del 2.º) y se para (fn_800CA904), con el calendario
 * Salida: una línea por fotograma o trama distinta (las 10 primeras por vídeo), el calendario por vídeo frente a Dolphin y un resumen;
 * código 0 = todo igual, 1 = algo distinto, 2 = uso o arranque, 3 = faltan funciones con C, 77 = sin la ISO o sin las referencias. */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#include "boot.h"
#include "game/game.h"
#include "game/hvqm4player.h"
#include "game/slib.h"
#include "guest/ppcfp.h"
#include "guestfn.h"
#include "guestmem.h"
#include "os/ai.h"
#include "os/gos.h"
#include "os/sonido.h"

void sha1_hex(const void* data, size_t len, char out[41]); /* port/src/sha1.c (scon4_guest) */
void fn_80014D2C(void);                                     /* game/tsk.c: las listas de tareas vacías */
extern void (*gos_video_hook)(u32 tipo, u32 dir, u32 bytes); /* os/pad.c (bloque A de movie_sub: 0 teselas, 1 búfer de AI DMA) */

#define VR_DEFAULT_THREAD 0x80244BD0u /* DefaultThread del DOL (dolvars.h, generada: sin incluirla) */
#define VR_HEAP_LO 0x80400000u        /* montón del SO (__OSCurrHeap): el hilo A de la herramienta */
#define VR_HEAP_HI 0x80800000u
#define VR_POOL_LO 0x80800000u        /* el pool de SLIB (lbl_80222BA8): lo que reserva el reproductor del juego */
#define VR_POOL_HI 0x81700000u
#define VR_HMW 0x80240358u            /* lbl_80240358: el estado de movie_sub (+0 reproductor, +0x34/+0x38 ancho/alto, +0x44 mostrados…) */
#define VR_MAXDIST 10
#define VR_HMW_U32(off) (DP(gu32, VR_HMW + (off))->v)

static const char* const VR_FICH[4] = {"Tomy", "opening", "ending", "8ing"};
static const int VR_ORDEN[4] = {0, 3, 1, 2}; /* la escena 1 (Tomy, 8ing, opening) y luego el final */
static const int VR_A[4] = {1, 0, 0, 1};     /* el `a` de h4m_play (m_main.c / chr_obj.c); fn_800CC344 no lo usa */

/* Dolphin 2606 nogui (build/dolphin_video/vid_t1.txt, py/cal_dolphin.py): campos de VI desde la 1.ª lectura del anillo hasta el campo en el
 * que __VIRetraceHandler ve subir el contador de mostrados; intervalos; paridad del retraceCount (antes de sumar) en esos campos. */
static const struct { int hay, primero, n, iv1, iv2, iv3, par0, par1; } VR_DOLPHIN[4] = {
    {1, 50, 182, 1, 180, 0, 1, 181},   /* Tomy */
    {1, 47, 2190, 1, 2188, 0, 2189, 1}, /* opening */
    {0, 0, 0, 0, 0, 0, 0, 0},          /* ending: sin medir en Dolphin (se lanza al final de la historia) */
    {1, 14, 90, 1, 87, 1, 89, 1},      /* 8ing */
};
/* RKO (23/11/26 19:16) — T8.23 (C): DIFERENCIAS CONOCIDAS con Dolphin, medidas y explicadas (decisión del usuario del 23/11/26). Un calendario igual a esta
 * fila cuenta como bueno (la salida dice «DIFERENCIA CONOCIDA» y por qué); cualquier otro, DISTINTO. Solo 8ing: es el único vídeo cuyo arranque
 * espera a la CPU (al_listo lo marca el último de sus 13 fotogramas, no el disco), así que su 1.er fotograma depende del tiempo de CPU sumado.
 * RKO (23/11/26 22:27) — T8.24 (B): la causa de T8.23 («P global > P de 8ing») ya no vale: desde T8.24 (C) el coste de fn_800CB8CC sale de los 17
 * flujos de cada P, ajustado con intervalos SIN copia de teselas entre medias; para los P de 8ing predice ≈ 234 k frente a 227,9 k medidos en
 * vid_t1, y el port no cobra el hilo de muestra (fn_800CCC20, ≈ 55 k por copia en Dolphin). Ese tiempo de CPU mal repartido (el resto,
 * probablemente el hilo de muestra) lleva su al_listo al otro lado del retrace 13 → el 1.er fotograma un campo más tarde (15 frente a 14) y,
 * como va por campo, la paridad al revés. */
static const struct { int hay, primero, n, iv1, iv2, iv3, par0, par1; const char* por; } VR_CONOCIDA[4] = {
    {0, 0, 0, 0, 0, 0, 0, 0, NULL},
    {0, 0, 0, 0, 0, 0, 0, 0, NULL},
    {0, 0, 0, 0, 0, 0, 0, 0, NULL},
    {1, 15, 90, 1, 87, 1, 1, 89, "tiempo de CPU del arranque de 8ing mal repartido (P predicho ~234 k > 227,9 k; hilo de muestra sin cobrar): +1 campo y paridad al revés"},
};

typedef struct VrPlan { int quiero[4]; int rc; } VrPlan;
typedef struct VrFot { char fich[16]; u32 idx; char sha[3][41]; u32 fnv[3]; } VrFot;
typedef struct VrTra { char fich[16]; u32 trama, tipo, muestras; char sha[41]; } VrTra;

/* el estado de la herramienta: el gancho de vídeo y el retrace de VI no tienen contexto (tools/estado_host.tsv: herramienta) */
typedef struct VrCtx {
    VrFot* fot;
    int nfot;
    VrTra* tra;
    int ntra;
    int verbose, uno;
    /* el vídeo en curso */
    int vid;               /* índice de h4m_play */
    u32 tramas;
    u32 nodo_ant, pcm_ant; /* el nodo de PCM en curso (+0x26C) y su muestra siguiente (+0x268) en el búfer de AI anterior */
    u8* plano;             /* Y, U y V sacados de las teselas (host) */
    int dist_f, dist_a, malos_f, malos_a;
    /* el calendario */
    u32 campos;            /* campos de VI vistos */
    u32 campo_abre;        /* campo de la 1.ª lectura (h4m_load_) */
    u32 vistos_ant;
    u32 cal_n, cal_primero, cal_iv[4], cal_par[2], cal_ult;
    int heap, abierto, hay_listo, hay_sh;
    struct VrPlan* plan;
    OSTime t_abre, t_listo, t_sh; /* hitos en ticks (-v): la 1.ª lectura, al_listo, el 1.er fotograma */
} VrCtx;
static VrCtx* vr;

static u32 be32(const u8* p) { return (u32)p[0] << 24 | (u32)p[1] << 16 | (u32)p[2] << 8 | p[3]; }
static u32 fnv_pal(const u8* p, u32 n) {
    u32 h = 0x811C9DC5u;
    for (u32 i = 0; i + 4 <= n; i += 4) h = (h ^ be32(p + i)) * 0x01000193u;
    return h;
}

static int lee_fot(VrCtx* c, const char* ruta) {
    FILE* f = fopen(ruta, "r");
    char l[512];
    int cap = 0;
    if (!f) return -1;
    while (fgets(l, sizeof l, f)) {
        VrFot r;
        char tipo[8];
        u32 disp;
        if (sscanf(l, "%15s %u %7s %u %40s %40s %40s %x %x %x", r.fich, &r.idx, tipo, &disp, r.sha[0], r.sha[1], r.sha[2], &r.fnv[0],
                   &r.fnv[1], &r.fnv[2]) != 10)
            continue;
        if (c->nfot == cap) {
            VrFot* n = realloc(c->fot, (size_t)(cap = cap ? 2 * cap : 8192) * sizeof *n);
            if (!n) return fclose(f), -1;
            c->fot = n;
        }
        c->fot[c->nfot++] = r;
    }
    fclose(f);
    return c->nfot ? 0 : -1;
}
static int lee_tra(VrCtx* c, const char* ruta) {
    FILE* f = fopen(ruta, "r");
    char l[512];
    int cap = 0;
    if (!f) return -1;
    while (fgets(l, sizeof l, f)) {
        VrTra r;
        u32 gop;
        if (sscanf(l, "%15s %u %u %u %u %40s", r.fich, &r.trama, &gop, &r.tipo, &r.muestras, r.sha) != 6) continue;
        if (c->ntra == cap) {
            VrTra* n = realloc(c->tra, (size_t)(cap = cap ? 2 * cap : 8192) * sizeof *n);
            if (!n) return fclose(f), -1;
            c->tra = n;
        }
        c->tra[c->ntra++] = r;
    }
    fclose(f);
    return c->ntra ? 0 : -1;
}
static const VrFot* busca_fot(const char* fich, u32 idx) {
    for (int i = 0; i < vr->nfot; i++)
        if (vr->fot[i].idx == idx && !strcmp(vr->fot[i].fich, fich)) return &vr->fot[i];
    return NULL;
}
static const VrTra* busca_tra(const char* fich, u32 k) {
    for (int i = 0; i < vr->ntra; i++)
        if (vr->tra[i].trama == k && !strcmp(vr->tra[i].fich, fich)) return &vr->tra[i];
    return NULL;
}

/* las teselas de fn_800C9DCC (Y en I8: teselas de 8×4, 4 filas de 8 B; UV en IA8 detrás: teselas de 4×4 con U,V por píxel) de vuelta a
 * Y de w×h y U, V de (w/2)×(h/2) seguidos, como los deja el decodificador. Solo para w múltiplo de 8 y h de 8 (640×480) */
static void deshaz_teselas(const u8* t, u8* o, u32 w, u32 h) {
    u32 aw = w / 2, ah = h / 2;
    u8 *y = o, *u = o + w * h, *v = u + aw * ah;
    for (u32 f = 0; f < h; f += 4)
        for (u32 x = 0; x < w; x += 8)
            for (u32 r = 0; r < 4; r++, t += 8) memcpy(y + (f + r) * w + x, t, 8);
    for (u32 f = 0; f < ah; f += 4)
        for (u32 x = 0; x < aw; x += 4)
            for (u32 r = 0; r < 4; r++, t += 8)
                for (u32 j = 0; j < 4; j++) u[(f + r) * aw + x + j] = t[2 * j], v[(f + r) * aw + x + j] = t[2 * j + 1];
}

/* el fotograma idx que se acaba de mostrar (Y, U y V en el host) frente a su fila */
static void compara_fot(const u8* o, u32 w, u32 h, u32 idx) {
    const char* nom = VR_FICH[vr->vid];
    u32 ny = w * h, nc = (w / 2) * (h / 2);
    char s[3][41];
    u32 fv[3];
    sha1_hex(o, ny, s[0]), sha1_hex(o + ny, nc, s[1]), sha1_hex(o + ny + nc, nc, s[2]);
    fv[0] = fnv_pal(o, ny), fv[1] = fnv_pal(o + ny, nc), fv[2] = fnv_pal(o + ny + nc, nc);
    const VrFot* r = busca_fot(nom, idx);
    int igual = r != NULL;
    for (int q = 0; q < 3 && r; q++) igual &= !strcmp(r->sha[q], s[q]) && r->fnv[q] == fv[q];
    if (igual) return;
    vr->dist_f++;
    if (vr->malos_f++ < VR_MAXDIST)
        printf("  %s: fotograma mostrado %u DISTINTO (campo %u): Y %08X U %08X V %08X; referencia %s\n", nom, idx, vr->campos, fv[0], fv[1],
               fv[2], r ? "otra" : "sin fila");
}

/* una trama de la cola de PCM (el nodo que acaba de tomar el callback de AI): bytes = muestras × 4, s16 big-endian; la referencia, en
 * little-endian (video_audio.c) */
static void compara_tra(u32 buf, u32 bytes) {
    const char* nom = VR_FICH[vr->vid];
    u32 k = vr->tramas++;
    const u8* o = DP(u8, buf);
    u8* le = malloc(bytes ? bytes : 1);
    char s[41];
    if (bytes) (void)DP(u8, buf + bytes - 1);
    for (u32 i = 0; i + 1 < bytes; i += 2) le[i] = o[i + 1], le[i + 1] = o[i];
    sha1_hex(le, bytes, s);
    free(le);
    const VrTra* r = busca_tra(nom, k);
    if (r && r->muestras * 4 == bytes && !strcmp(r->sha, s)) return;
    vr->dist_a++;
    if (vr->malos_a++ < VR_MAXDIST)
        printf("  %s: trama de audio %u DISTINTA (%u B; referencia %s)\n", nom, k, bytes, r ? "otra" : "sin fila");
}

/* el gancho del bloque A (gos_video_hook): 0 = fn_800CCC20 dejó un fotograma en las teselas (dir = +0x288), 1 = fn_800CC97C entrega un
 * búfer de AI DMA (en interrupción). Solo lee la RAM de consola */
static void vr_hook(u32 tipo, u32 dir, u32 bytes) {
    VrCtx* c = vr;
    if (!c) return;
    if (tipo == 0) {
        u32 w = VR_HMW_U32(0x34), h = VR_HMW_U32(0x38), idx = VR_HMW_U32(0x44) - 1;
        if (!c->hay_sh) c->hay_sh = 1, c->t_sh = OSGetTime();
        if (w * h + (w / 2) * (h / 2) * 2 != bytes || w % 8 || h % 8 || w * h > 640 * 480) {
            vr->dist_f++;
            if (vr->malos_f++ < VR_MAXDIST) printf("  %s: fotograma %u de %ux%u (%u B): no se comprueba\n", VR_FICH[c->vid], idx, w, h, bytes);
            return;
        }
        (void)DP(u8, dir + bytes - 1);
        deshaz_teselas(DP(u8, dir), c->plano, w, h);
        compara_fot(c->plano, w, h, idx);
    } else if (tipo == 1) {
        u32 nodo = VR_HMW_U32(0x26C), pcm = VR_HMW_U32(0x268);
        if (!c->hay_listo) c->hay_listo = 1, c->t_listo = OSGetTime(); /* fn_800CCBAC llama al callback una vez al ponerlo */
        if (nodo != 0 && (nodo != c->nodo_ant || pcm < c->pcm_ant)) {
            H4PcmNodo* n = DP(H4PcmNodo, nodo);
            compara_tra(n->buf, n->bytes);
        }
        c->nodo_ant = nodo, c->pcm_ant = pcm;
    }
}

/* el retrace (post): el campo, como el gancho de __VIRetraceHandler en Dolphin (retraceCount antes de sumar y el contador de mostrados) */
static void vr_vi(u32 cuenta) {
    VrCtx* c = vr;
    u32 vistos = VR_HMW_U32(0x44);
    c->campos++;
    if (c->verbose > 1 && c->campos % 30 == 0)
        fprintf(stderr, "  [campo %u: máquina %d, estado %d, mostrados %u, tramas %u]\n", c->campos, (int)lbl_8022342C.result,
                (int)VR_HMW_U32(0x3C), vistos, c->tramas);
    if (c->abierto && VR_HMW_U32(0x0) != 0 && vistos != c->vistos_ant) {
        u32 n = c->cal_n++;
        if (n == 0) c->cal_primero = c->campos - c->campo_abre;
        else {
            u32 d = c->campos - c->cal_ult;
            c->cal_iv[d < 3 ? d : 3]++;
        }
        c->cal_par[(cuenta - 1) & 1]++;
        c->cal_ult = c->campos;
    }
    c->vistos_ant = vistos;
}

/* el hilo A de h4m_play (fn_800CC1B8), solo en lo del vídeo: en reproducción (+0x4C == 2) arranca el decodificador (fn_800CCD50) y, cuando
 * el reproductor deja de estar vivo (fn_800CCD04() == 0), pasa a parar. --uno: fn_800CA904 a los 30 fotogramas (herramienta) */
static void* vr_hilo_a(void* arg) {
    VrCtx* c = arg;
    while (lbl_8022342C.result >= 0) {
        if (lbl_8022342C.result == 2) {
            if (c->uno && fn_800CCD40() >= 30 && VR_HMW_U32(0x0) != 0) fn_800CA904(DP(HVQM4Player, VR_HMW_U32(0x0)));
            fn_800CCD50();
            if (fn_800CCD04() == 0) lbl_8022342C.result = lbl_8022342C.result + 1;
        }
        VIWaitForRetrace();
    }
    return NULL;
}

/* la diferencia conocida (VR_CONOCIDA) cuenta como buena, dicha en la salida (T8.23, C) */
static int vr_conocida(int k) {
    const VrCtx* c = vr;
    return VR_CONOCIDA[k].hay && c->cal_primero == (u32)VR_CONOCIDA[k].primero && c->cal_n == (u32)VR_CONOCIDA[k].n &&
           c->cal_iv[1] == (u32)VR_CONOCIDA[k].iv1 && c->cal_iv[2] == (u32)VR_CONOCIDA[k].iv2 && c->cal_iv[3] == (u32)VR_CONOCIDA[k].iv3 &&
           c->cal_par[0] == (u32)VR_CONOCIDA[k].par0 && c->cal_par[1] == (u32)VR_CONOCIDA[k].par1;
}

static int vr_cal(int k) {
    VrCtx* c = vr;
    int ok = 1;
    printf("  %s: calendario: 1.er fotograma mostrado a los %u campos de la 1.ª lectura; intervalos 1:%u 2:%u 3+:%u; paridad del retraceCount 0:%u "
           "1:%u (%u mostrados)",
           VR_FICH[k], c->cal_primero, c->cal_iv[1], c->cal_iv[2], c->cal_iv[3], c->cal_par[0], c->cal_par[1], c->cal_n);
    if (c->verbose)
        printf(" [hitos desde la 1.ª lectura: al_listo +%lld, 1.er fotograma +%lld ticks]", (long long)(c->t_listo - c->t_abre),
               (long long)(c->t_sh - c->t_abre));
    if (!VR_DOLPHIN[k].hay || c->uno) {
        printf("%s\n", c->uno ? "" : " (sin medida de Dolphin)");
        return 1;
    }
    ok = c->cal_primero == (u32)VR_DOLPHIN[k].primero && c->cal_n == (u32)VR_DOLPHIN[k].n && c->cal_iv[1] == (u32)VR_DOLPHIN[k].iv1 &&
         c->cal_iv[2] == (u32)VR_DOLPHIN[k].iv2 && c->cal_iv[3] == (u32)VR_DOLPHIN[k].iv3 && c->cal_par[0] == (u32)VR_DOLPHIN[k].par0 &&
         c->cal_par[1] == (u32)VR_DOLPHIN[k].par1;
    printf("; Dolphin: %d campos, 1:%d 2:%d 3+:%d, paridad 0:%d 1:%d → %s\n", VR_DOLPHIN[k].primero, VR_DOLPHIN[k].iv1, VR_DOLPHIN[k].iv2,
           VR_DOLPHIN[k].iv3, VR_DOLPHIN[k].par0, VR_DOLPHIN[k].par1,
           ok ? "IGUAL" : vr_conocida(k) ? "DIFERENCIA CONOCIDA" : "DISTINTO");
    if (!ok && vr_conocida(k)) {
        printf("  %s: diferencia conocida con Dolphin: %s\n", VR_FICH[k], VR_CONOCIDA[k].por);
        ok = 1;
    }
    return ok;
}

/* un vídeo, como h4m_play: la máquina real en este hilo (el B) y el hilo A */
static int vr_video(int k) {
    VrCtx* c = vr;
    OSThread* th = (OSThread*)OSAllocFromHeap(c->heap, 0x318);
    u8* pila = OSAllocFromHeap(c->heap, 0x1000);
    int rc = 0;

    c->vid = k, c->tramas = 0, c->malos_f = c->malos_a = 0, c->nodo_ant = c->pcm_ant = 0, c->vistos_ant = 0;
    c->abierto = c->hay_listo = c->hay_sh = 0;
    c->cal_n = c->cal_primero = c->cal_ult = 0;
    memset(c->cal_iv, 0, sizeof c->cal_iv), memset(c->cal_par, 0, sizeof c->cal_par);
    lbl_8022342C.result = 0; /* h4m_play: GameState+0x4C/+0x50 a 0 */
    lbl_8022342C.unk50 = 0;
    OSCreateThread(th, vr_hilo_a, c, pila + 0x1000, 0x1000, 14, 0);
    OSResumeThread(th);
    while (lbl_8022342C.result >= 0) {
        s32 st = lbl_8022342C.result;
        /* RKO (23/11/26 18:55) — T8.23 (B): la herramienta encadena los vídeos sin el bucle del juego, que llama a h4m_play en frames lógicos de 2
         * campos: en Dolphin la 1.ª lectura (h4m_load_) cae siempre en un campo con VIGetRetraceCount() IMPAR (el gancho de VI apunta 206,
         * 632 y 838 antes de sumar; C, AVISOS 18:53). Lo mismo aquí: si toca abrir en un campo par, se espera uno (solo la herramienta; el
         * juego no pasa por aquí). */
        if (st == 1 && (VIGetRetraceCount() & 1u) == 0) {
            VIWaitForRetrace();
            continue;
        }
        if (st == 1) {
            c->campo_abre = c->campos;
            c->t_abre = OSGetTime();
            c->abierto = 1;
        }
        fn_800CC344(st, k, VR_A[k]);
        if (st == 1) {
            if (c->verbose) fprintf(stderr, "  %s: abierto en el campo %u\n", VR_FICH[k], c->campos);
            if (VR_HMW_U32(0x0) == 0) { /* fn_800CAC08 falló: en el juego el vídeo no acabaría nunca (fn_800CCD04 = 2) */
                fprintf(stderr, "video reproductor: %s: h4m_load_ no abre el fichero\n", VR_FICH[k]);
                lbl_8022342C.result = 3;
                rc = -1;
            }
        }
        VIWaitForRetrace();
    }
    OSJoinThread(th, NULL);
    OSFreeToHeap(c->heap, pila);
    OSFreeToHeap(c->heap, (void*)th);
    return rc;
}

/* RKO (23/11/26 19:33) — T8.23 (R): el callback de AI DMA «de antes». En el juego, con el sonido encendido, MusyX tiene puesto el suyo cuando empieza cada
 * vídeo: fn_800CCBAC lo guarda en +0x24C y fn_800CCDB0 lo devuelve al parar (solo si +0x24C ≠ 0). La herramienta no tiene MusyX: sin esto
 * AIRegisterDMACallback devuelve NULL, +0x24C queda a 0 y, tras el 1.er vídeo, fn_800CC97C SIGUE de callback de AI: en el vídeo siguiente
 * empieza a sacar PCM de la cola en cuanto fn_800CCD50 pone el estado 1, antes de al_listo (y el hito «al_listo» de -v sale de ese callback
 * suelto). Uno que no hace nada (la AI DMA repite su búfer, como el hardware) deja cada vídeo como en el juego. */
static void vr_ai_antes(void) {}

static void vr_main(void) {
    VrCtx* c = vr;
    VrPlan* pl = c->plan;
    int tot_f = 0, tot_a = 0, df = 0, da = 0, cal_mal = 0;

    OSSetThreadPriority(OSGetCurrentThread(), 15); /* el hilo B de h4m_play */
    VIInit();
    AIInit(NULL);
    AISetDSPSampleRate(AI_SAMPLERATE_32KHZ);
    VISetPostRetraceCallback(vr_vi);
    M_Init((MHeap*)lbl_80222BA8, DP(void, VR_POOL_LO), VR_POOL_HI - VR_POOL_LO);
    fn_80014D2C();
    gos_video_hook = vr_hook;
    AIRegisterDMACallback(vr_ai_antes); /* T8.23 (R): el de MusyX en el juego (arriba) */
    for (int o = 0; o < 4; o++) {
        int k = VR_ORDEN[o];
        if (!pl->quiero[k]) continue;
        c->dist_f = c->dist_a = 0;
        if (vr_video(k) != 0) {
            pl->rc = 2;
            continue;
        }
        u32 mostrados = VR_HMW_U32(0x44);
        tot_f += (int)mostrados, tot_a += (int)c->tramas, df += c->dist_f, da += c->dist_a;
        printf("video reproductor: %s: %d/%u fotogramas mostrados iguales a la referencia, %d/%u tramas de audio iguales\n", VR_FICH[k],
               (int)mostrados - c->dist_f, mostrados, (int)c->tramas - c->dist_a, c->tramas);
        if (!vr_cal(k)) cal_mal++;
    }
    gos_video_hook = NULL;
    VISetPostRetraceCallback(NULL);
    printf("video reproductor: %d/%d fotogramas, %d/%d tramas de audio iguales; calendario %s\n", tot_f - df, tot_f, tot_a - da, tot_a,
           c->uno ? "sin comparar (--uno)" : cal_mal ? "DISTINTO de Dolphin" : "igual a Dolphin (o diferencia conocida, dicha arriba)");
    if (pl->rc == 0 && (df || da || cal_mal)) pl->rc = 1;
}

/* las del reproductor con C (si no, el stub débil): las 60 de HVQM4PlayerEx.c y las 28 de movie_sub_HVQM.c */
static int faltan(void) {
    static const u32 A[] = {0x800C9DCC, 0x800CA11C, 0x800CA124, 0x800CA12C, 0x800CA154, 0x800CA17C, 0x800CA1A4, 0x800CA1CC, 0x800CA1D4,
                            0x800CA20C, 0x800CA288, 0x800CA2FC, 0x800CA36C, 0x800CA3F8, 0x800CA514, 0x800CA51C, 0x800CA554,
                            0x800CA5D0, 0x800CA644, 0x800CA718, 0x800CA7A8, 0x800CA904, 0x800CA918, 0x800CA924, 0x800CAA00,
                            0x800CAA24, 0x800CAA2C, 0x800CAA34, 0x800CAB14, 0x800CAB1C, 0x800CAB24, 0x800CAB2C, 0x800CAB34,
                            0x800CAB3C, 0x800CAB44, 0x800CAB6C, 0x800CAB78, 0x800CAC00, 0x800CAC08, 0x800CB000, 0x800CB120,
                            0x800CB378, 0x800CB540, 0x800CB5D0, 0x800CB644, 0x800CB6E0, 0x800CB7DC, 0x800CB8CC, 0x800CBA88,
                            0x800CBCF8, 0x800CC344,
                            /* movie_sub_HVQM.c: las 17 de T8.23 y el anillo de T8.22 */
                            0x800CC43C, 0x800CC550, 0x800CC5EC, 0x800CC614, 0x800CC698, 0x800CC6BC, 0x800CC6E8, 0x800CC714,
                            0x800CC884, 0x800CC97C, 0x800CCBAC, 0x800CCC20, 0x800CCD04, 0x800CCD40, 0x800CCD50, 0x800CCDB0,
                            0x800CCF3C, 0x800CD0AC, 0x800CD17C, 0x800CD398, 0x800CD3A0, 0x800CD4F0, 0x800CD654, 0x800CD68C,
                            0x800CD708, 0x800CD8C8, 0x800CD95C, 0x800CD9F4};
    int n = 0;
    for (unsigned i = 0; i < sizeof A / sizeof A[0]; i++) {
        const GuestFn* g = gfn_by_guest(A[i]);
        if (!g || gfn_is_unimpl(g)) {
            if (!n) fprintf(stderr, "video reproductor: faltan funciones con C del port:");
            fprintf(stderr, " %08X", (unsigned)A[i]);
            n++;
        }
    }
    if (n) fprintf(stderr, "\n");
    return n;
}

int scon4_video_repro(int argc, char** argv) {
    VrCtx c;
    VrPlan pl;
    const char *isop = NULL, *ref = "build/hvqm4_ref/fotogramas.tsv", *refa = "build/hvqm4_ref/audio.tsv";
    int alguno = 0;

    memset(&c, 0, sizeof c), memset(&pl, 0, sizeof pl);
    for (int i = 2; i < argc; i++) {
        if (!strcmp(argv[i], "--ref") && i + 1 < argc) ref = argv[++i];
        else if (!strcmp(argv[i], "--audio") && i + 1 < argc) refa = argv[++i];
        else if (!strcmp(argv[i], "--uno")) c.uno = 1;
        else if (!strcmp(argv[i], "-v")) c.verbose++;
        else if (!strcmp(argv[i], "--fichero") && i + 1 < argc) {
            const char* n = argv[++i];
            int k = -1;
            for (int q = 0; q < 4; q++)
                if (!strcmp(n, VR_FICH[q])) k = q;
            if (k < 0) return fprintf(stderr, "video reproductor: --fichero %s (Tomy, opening, ending, 8ing)\n", n), 2;
            pl.quiero[k] = alguno = 1;
        } else if (argv[i][0] != '-' && !isop) isop = argv[i];
        else return fprintf(stderr, "uso: scon4-core video reproductor ISO [--ref TSV] [--audio TSV] [--fichero F]… [--uno] [-v]\n"), 2;
    }
    if (!isop) return fprintf(stderr, "uso: scon4-core video reproductor ISO [--ref TSV] [--audio TSV] [--fichero F]… [--uno] [-v]\n"), 2;
    if (c.uno && !alguno) pl.quiero[0] = alguno = 1;
    if (!alguno) pl.quiero[0] = pl.quiero[1] = pl.quiero[2] = pl.quiero[3] = 1;
    if (access(isop, R_OK) != 0) return fprintf(stderr, "video reproductor: sin la ISO %s\n", isop), 77;
    if (lee_fot(&c, ref) != 0 || lee_tra(&c, refa) != 0)
        return fprintf(stderr, "video reproductor: sin las referencias %s / %s (tools/hvqm4/oraculo.sh)\n", ref, refa), 77;
    if (c.verbose > 1) fprintf(stderr, "  [referencias: %d fotogramas, %d tramas]\n", c.nfot, c.ntra);
    if (faltan()) return free(c.fot), free(c.tra), 3;
    c.plano = malloc(640 * 480 * 3 / 2);
    if (!c.plano) return free(c.fot), free(c.tra), 2;
    BootState bs;
    if (gmem_init() != 0 || boot_from_iso(isop, &bs) != 0 || gos_dvd_mount(isop) != 0)
        return fprintf(stderr, "video reproductor: no arranca la ISO %s\n", isop), free(c.plano), 2;
    vr = &c;
    c.plan = &pl;
    gos_sonido_fijar(1); /* la AI DMA virtual (sin salida del host: nadie llama a au_abrir) */
    PPC_SET_NI(1);
    gos_init(VR_DEFAULT_THREAD);
    gos_set_busy_ticks(1024);
    {
        void* lo = OSInitAlloc(DP(void, VR_HEAP_LO), DP(void, VR_HEAP_HI), 1);
        c.heap = OSCreateHeap(lo, DP(void, VR_HEAP_HI));
        OSSetCurrentHeap(c.heap);
    }
    if (c.verbose)
        printf("video reproductor: montón %d; pool de SLIB %08X-%08X; el reproductor reserva con fn_800CC6E8 (F_LoadMalloc)\n", c.heap,
               VR_POOL_LO, VR_POOL_HI);
    gos_run_main(vr_main);
    vr = NULL;
    free(c.fot), free(c.tra), free(c.plano);
    return pl.rc;
}
