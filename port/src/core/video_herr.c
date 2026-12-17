/* RKO (23/11/26 06:52) — T8.20 (D): `scon4-core video comprobar`, la comprobación de extremo a extremo del decodificador HVQM4 del port
 * (port/src/hvqm4/, contrato port/include/hvqm4/hvqm4_port.h): decodifica con el C del port los fotogramas I de los 4 .h4m de G4NJDA
 * y compara sha1 y FNV-1a de los planos Y/U/V con la referencia de T8.19 (build/hvqm4_ref/fotogramas.tsv, el oráculo de Tilka, igual
 * al juego en Dolphin en los 5670 fotogramas).
 *   - Como el reproductor (fn_800CAC08 → fn_800CB8CC): la RAM de consola la deja boot_from_iso (el DOL: sus tablas y su .bss), y
 *     SeqObj, VideoInfo, workbuff, el fotograma y present van en la ventana de gmem (la zona del modo hvqm4 de ppcdiff, 0x80A00000…:
 *     así los volcados de las dos herramientas se comparan byte a byte). Por fichero: HVQM4InitDecoder, HVQM4InitSeqObj(seq, info de la
 *     cabecera +0x34), HVQM4BuffSize, HVQM4SetBuffer; por fotograma I: HVQM4DecodeIpic(seq, fotograma + 4, present). Cada I sale de un
 *     SetBuffer limpio (el asm del juego da la referencia así en los 190: `ppcdiff --mode hvqm4 --mode-opt todos`); con --seguido, los
 *     I de un fichero van uno tras otro sobre el mismo estado (sin las P, que son de T8.21).
 *   - Los .h4m se leen de la ISO por el FST con el lector del port (port/src/audio/iso.c), sin extraer nada.
 *   - Las 21 funciones de T8.20 tienen que tener C: si alguna sigue en el stub débil (gfn_is_unimpl), se dice cuáles faltan y se
 *     sale con 3 sin decodificar (el asm, en el intérprete de ppcdiff: --mode-opt todos).
 * Uso: scon4-core video comprobar ISO [--ref TSV] [--fichero NOMBRE]… [--uno] [--seguido] [--volcar DIR] [--asm-volcado DIR] [-v]
 *   --ref TSV           la referencia (por defecto build/hvqm4_ref/fotogramas.tsv relativo al directorio actual)
 *   --fichero NOMBRE    Tomy, opening, ending u 8ing (repetible; por defecto los cuatro)
 *   --uno               solo el I de en medio de cada fichero (el de `ppcdiff --mode hvqm4` por defecto; la prueba ctest)
 *   --volcar DIR        escribe present de cada I DISTINTO en DIR/<fichero>_<idx>.port.yuv (solo bajo build/ si DIR está en un git)
 *   --asm-volcado DIR   el primer byte distinto frente a DIR/<fichero>_<idx>.yuv (`ppcdiff … --mode hvqm4 --mode-opt todos
 *                       --mode-opt volcar=DIR`): plano, x, y y bloque 4×4
 * Salida: una línea por I distinto y un resumen por fichero; código 0 = todos iguales, 1 = alguno distinto, 2 = uso o lectura,
 * 3 = faltan funciones con C, 77 = sin la ISO o sin la referencia (la prueba ctest se salta).
 * RKO (23/11/26 10:28) — T8.21 (D): los 5670 fotogramas, I y P EN ORDEN, como el reproductor (fn_800CB8CC): un SetBuffer por fichero y las
 * tres imágenes con su intercambio (pasada +0x3F4 = img1 0x80AC0000, presente +0x3F8 = img0 0x80A40000, futura +0x3FC = img2
 * 0x80B40000 al empezar; antes de un I o un P, pasada ↔ futura; P → HVQM4DecodePpic(seq, f + 4, presente, pasada); tras un I o un P,
 * presente ↔ futura), igual que el modo hvqm4 de ppcdiff con P. Cada fotograma se compara con su fila de fotogramas.tsv.
 *   (por defecto)       todos los fotogramas de cada fichero, en orden desde un único SetBuffer
 *   --uno               el GOP del I de en medio de cada fichero (desde un SetBuffer limpio: lo que hace ppcdiff con p=), la prueba ctest
 *   --hasta N           solo los N primeros fotogramas de cada fichero (índice < N)
 *   --solo-i [--seguido]  lo de T8.20: solo los I, cada uno desde un SetBuffer limpio (o seguidos sobre el mismo estado)
 *   --volcar / --asm-volcado  como antes, con cualquier fotograma (los 10 primeros distintos de cada fichero): el volcado del asm sale de
 *                       `ppcdiff … --mode hvqm4 --mode-opt todos=seguido --mode-opt hasta=N --mode-opt volcar=DIR` (en orden, como
 *                       aquí) o de `--mode-opt idx=K --mode-opt volcar=DIR` (desde el I anterior)
 *   Faltan funciones con C: las 36 (las 21 de T8.20 y las 15 de los P/B), o las 21 con --solo-i. */
#include <errno.h>
#include <limits.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#include <unistd.h>

#include "audio/iso.h"
#include "boot.h"
#include "guestfn.h"
#include "guestmem.h"
#include "hvqm4/hvqm4_port.h"

void sha1_hex(const void* data, size_t len, char out[41]); /* port/src/sha1.c (scon4_guest) */
int scon4_video_audio(int argc, char** argv); /* RKO (23/11/26 10:30) — T8.21 (D): `scon4-core video audio …` de E (src/core/video_audio.c; argv[0] = "video") */
int scon4_video_repro(int argc, char** argv); /* RKO (23/11/26 14:01) — T8.22 (D): `scon4-core video reproductor …` (src/core/video_repro.c) */

/* la zona (la misma que el modo hvqm4 de tools/ppcdiff/harness.c) */
#define VH_SEQ 0x80A00000u
#define VH_INFO 0x80A00040u
#define VH_WB 0x80A00100u
#define VH_WB_MAX (0x80A20000u - VH_WB)
#define VH_FRAME 0x80A20000u
#define VH_FRAME_MAX 0x20000u
#define VH_OUT 0x80A40000u
#define VH_OUT_MAX 0x78000u
#define VH_IMG1 0x80AC0000u /* T8.21 (D): las otras dos imágenes del reproductor (como en ppcdiff) */
#define VH_IMG2 0x80B40000u
#define VH_IMG_FIN 0x80BB8000u

static const char* const VH_NOMBRES[4] = {"Tomy", "opening", "ending", "8ing"}; /* lbl_80210578 (índice de h4m_play) */

/* las 21 de T8.20 y las 15 de T8.21 (D) con su dirección en el DOL (config/G4NJDA/symbols.txt) */
static const struct { const char* n; u32 a; } VH_FUNCS[36] = {
    {"_readTree", 0x801D975C}, {"getByte", 0x801D9D70}, {"getBit", 0x801D9DD0}, {"readTree", 0x801D9E10},
    {"Ipic_BasisNumDec", 0x801D9E80}, {"IpicDcvDec", 0x801DA13C}, {"MakeNest", 0x801DA314}, {"MakeNestMinMax", 0x801DA6B4},
    {"WeightImBlock", 0x801DA7CC}, {"IntraAotBlock", 0x801DA97C}, {"GetAotSum", 0x801DABA4}, {"GetAotBasis", 0x801DAE1C},
    {"GetAot1", 0x801DB0BC}, {"IpicBlockDec", 0x801DB3C4}, {"IpicLineDec", 0x801DB508}, {"IpicPlaneDec", 0x801DB5E4},
    {"HVQM4InitDecoder", 0x801DDCA8}, {"HVQM4InitSeqObj", 0x801DDECC}, {"HVQM4BuffSize", 0x801DDEF0},
    {"HVQM4SetBuffer", 0x801DDF58}, {"HVQM4DecodeIpic", 0x801DE61C},
    /* T8.21: los P/B */
    {"_MotionComp_00", 0x801DB6D8}, {"_MotionComp_10", 0x801DB6FC}, {"_MotionComp_01", 0x801DB820}, {"_MotionComp_11", 0x801DB934},
    {"decode_PB_cc", 0x801DBAA8}, {"PrediAotBlock", 0x801DBE9C}, {"GetMCAotSum", 0x801DC544}, {"GetMCAotBasis", 0x801DC7BC},
    {"GetMCAot1", 0x801DCBA8}, {"MCBlockDecMCNest", 0x801DCD34}, {"MCBlockDecDCNest", 0x801DCF3C}, {"spread_PB_descMap", 0x801DD0EC},
    {"BpicPlaneDec", 0x801DD6B4}, {"HVQM4DecodePpic", 0x801DEA70}, {"HVQM4DecodeBpic", 0x801DEA94}};

static u32 be32(const u8* p) { return (u32)p[0] << 24 | (u32)p[1] << 16 | (u32)p[2] << 8 | p[3]; }

/* FNV-1a de 32 bits sobre palabras big-endian (el formato de build/hvqm4_ref; n múltiplo de 4) */
static u32 fnv_pal(const u8* p, u32 n) {
    u32 h = 0x811C9DC5u;
    for (u32 i = 0; i + 4 <= n; i += 4) h = (h ^ be32(p + i)) * 0x01000193u;
    return h;
}

typedef struct VhRef { char fich[16]; u32 idx; char sha[3][41]; u32 fnv[3]; } VhRef;
/* la referencia leída (sin estáticos: es una herramienta, nada de tools/estado_host.tsv) */
typedef struct VhTabla { VhRef* r; int n; } VhTabla;

static int lee_ref(VhTabla* t, const char* ruta) {
    FILE* f = fopen(ruta, "r");
    char l[512];
    int cap = 0;
    if (!f) return -1;
    while (fgets(l, sizeof l, f)) {
        VhRef r;
        char tipo[8];
        u32 disp;
        if (sscanf(l, "%15s %u %7s %u %40s %40s %40s %x %x %x", r.fich, &r.idx, tipo, &disp, r.sha[0], r.sha[1], r.sha[2], &r.fnv[0],
                   &r.fnv[1], &r.fnv[2]) != 10)
            continue; /* la cabecera */
        if (t->n == cap) {
            cap = cap ? 2 * cap : 8192;
            t->r = realloc(t->r, (size_t)cap * sizeof *t->r);
            if (!t->r) return fclose(f), -1;
        }
        t->r[t->n++] = r;
    }
    fclose(f);
    return t->n ? 0 : -1;
}
static const VhRef* busca_ref(const VhTabla* t, const char* fich, u32 idx) {
    for (int i = 0; i < t->n; i++)
        if (t->r[i].idx == idx && !strcmp(t->r[i].fich, fich)) return &t->r[i];
    return NULL;
}

/* movie/<nombre>.h4m en el FST */
static int busca_fst(AuIso* iso, const char* nombre, u32* off, u32* tam) {
    u8 c[8];
    char quiero[32];
    if (au_iso_leer(iso, 0x424, 8, c) != 0) return -1;
    u32 fo = be32(c), fs = be32(c + 4);
    u8* f = malloc(fs);
    if (!f || au_iso_leer(iso, fo, fs, f) != 0) return free(f), -1;
    u32 n = be32(f + 8), fin_movie = 0;
    const char* strs = (const char*)f + 12 * n;
    int ok = -1;
    snprintf(quiero, sizeof quiero, "%s.h4m", nombre);
    for (u32 i = 1; i < n && ok; i++) {
        const u8* e = f + 12 * i;
        const char* nm = strs + (be32(e) & 0xFFFFFF);
        if (e[0] == 1) {
            if (!strcmp(nm, "movie")) fin_movie = be32(e + 8);
            continue;
        }
        if (i < fin_movie && !strcmp(nm, quiero)) *off = be32(e + 4), *tam = be32(e + 8), ok = 0;
    }
    free(f);
    return ok;
}

/* ¿se puede escribir en DIR? Fuera de un repositorio git o bajo su build/ (los datos del juego no se versionan). Se comprueba ANTES de
 * crear nada: la carpeta madre tiene que existir; DIR se crea solo si vale. */
static int destino_valido(const char* dir) {
    char tmp[PATH_MAX], madre[PATH_MAX], real[PATH_MAX], sube[PATH_MAX], g[PATH_MAX + 8];
    snprintf(tmp, sizeof tmp, "%s", dir);
    for (size_t n = strlen(tmp); n > 1 && tmp[n - 1] == '/'; n--) tmp[n - 1] = 0;
    char* b0 = strrchr(tmp, '/');
    const char* base = b0 ? b0 + 1 : tmp;
    if (!*base || !strcmp(base, ".") || !strcmp(base, "..")) return fprintf(stderr, "video: --volcar %s: ruta no válida\n", dir), 0;
    if (b0 == tmp) snprintf(madre, sizeof madre, "/");
    else if (b0) *b0 = 0, snprintf(madre, sizeof madre, "%s", tmp);
    else snprintf(madre, sizeof madre, ".");
    if (!realpath(madre, sube)) return fprintf(stderr, "video: --volcar %s: la carpeta madre no existe\n", dir), 0;
    if (snprintf(real, sizeof real, "%s/%s", strcmp(sube, "/") ? sube : "", base) >= (int)sizeof real) return 0;
    for (;;) {
        struct stat st;
        snprintf(g, sizeof g, "%s/.git", sube);
        if (stat(g, &st) == 0) {
            size_t n = strlen(sube);
            if (strncmp(real + n, "/build/", 7) == 0) break;
            fprintf(stderr, "video: %s está en el repositorio git %s y fuera de su build/: no escribo ahí\n", real, sube);
            return 0;
        }
        char* b = strrchr(sube, '/');
        if (b == NULL || b == sube) break;
        *b = 0;
    }
    if (mkdir(real, 0755) != 0 && errno != EEXIST) return fprintf(stderr, "video: no se puede crear %s: %s\n", real, strerror(errno)), 0;
    return 1;
}

/* el primer byte distinto frente al volcado del asm: plano, x, y, bloque 4×4 */
static void primer_distinto(const char* dir, const char* fich, u32 idx, const u8* p, u32 w, u32 h, u32 wc, u32 hc) {
    char r[PATH_MAX];
    u32 n = w * h + 2 * wc * hc;
    snprintf(r, sizeof r, "%s/%s_%u.yuv", dir, fich, idx);
    FILE* f = fopen(r, "rb");
    if (!f) {
        printf("    (sin el volcado del asm %s)\n", r);
        return;
    }
    u8* a = malloc(n);
    size_t le = a ? fread(a, 1, n, f) : 0;
    fclose(f);
    if (le != n) {
        printf("    (volcado del asm %s corto)\n", r);
        free(a);
        return;
    }
    u32 i = 0, ndif = 0;
    while (i < n && a[i] == p[i]) i++;
    for (u32 k = i; k < n; k++) ndif += a[k] != p[k];
    if (i == n) printf("    = volcado del asm %s (¿la referencia es otra?)\n", r);
    else {
        const char* pl = i < w * h ? "Y" : i < w * h + wc * hc ? "U" : "V";
        u32 o = i < w * h ? i : i < w * h + wc * hc ? i - w * h : i - w * h - wc * hc, ww = i < w * h ? w : wc;
        printf("    primer byte distinto del asm: plano %s, x %u, y %u (bloque 4×4 %u,%u): asm 0x%02X, port 0x%02X; %u bytes distintos\n",
               pl, o % ww, o / ww, o % ww / 4, o / ww / 4, a[i], p[i], ndif);
    }
    free(a);
}

typedef struct VhOpc {
    const char* ref;
    int uno, solo_i, seguido, verbose;
    long hasta;
    const char* volcar;
    const char* asmv;
    VhTabla tabla;
} VhOpc;

/* T8.21 (D): los fotogramas de vídeo de un fichero, en orden de decodificación (índice = el de fotogramas.tsv) */
typedef struct VhFich { u32 nv, ni; u32 *v_off, *v_tam, *i_v; u8* v_tipo; } VhFich;

static int indexa(AuIso* iso, u32 off, const u8* cab, VhFich* x) {
    u32 bloques = be32(cab + 0x18), pos = 0x44, cap = 0;
    memset(x, 0, sizeof *x);
    for (u32 b = 0; b < bloques; b++) {
        u8 bh[0x14];
        if (au_iso_leer(iso, off + pos, 0x14, bh) != 0) return -1;
        u32 p = pos + 0x14, fin = p + be32(bh + 4);
        while (p < fin) {
            u8 t[8];
            if (au_iso_leer(iso, off + p, 8, t) != 0) return -1;
            u32 id1 = (u32)t[0] << 8 | t[1], id2 = (u32)t[2] << 8 | t[3], ft = be32(t + 4);
            if (id1 == 1) {
                if (x->nv == cap) {
                    cap = cap ? 2 * cap : 256;
                    x->v_off = realloc(x->v_off, cap * 4), x->v_tam = realloc(x->v_tam, cap * 4), x->i_v = realloc(x->i_v, cap * 4);
                    x->v_tipo = realloc(x->v_tipo, cap);
                    if (!x->v_off || !x->v_tam || !x->i_v || !x->v_tipo) return -1;
                }
                if (id2 != 0x10 && id2 != 0x20 && id2 != 0x30) return fprintf(stderr, "video: fotograma %u de tipo 0x%x\n", x->nv, id2), -1;
                if (ft > VH_FRAME_MAX - 16) return fprintf(stderr, "video: fotograma %u de 0x%x B\n", x->nv, ft), -1;
                if (id2 == 0x10) x->i_v[x->ni++] = x->nv;
                x->v_off[x->nv] = p + 8, x->v_tam[x->nv] = ft, x->v_tipo[x->nv] = (u8)id2, x->nv++;
            }
            p += 8 + ft;
        }
        pos = fin;
    }
    return x->nv && x->v_tipo[0] == 0x10 ? 0 : (fprintf(stderr, "video: el fichero no empieza por un I\n"), -1);
}
static void suelta(VhFich* x) { free(x->v_off), free(x->v_tam), free(x->i_v), free(x->v_tipo); }

/* como el reproductor (fn_800CB120): la zona a 0 (como en ppcdiff), InitDecoder, InitSeqObj(seq, cabecera +0x34), BuffSize, SetBuffer */
static int api(const u8* cab) {
    HVQM4SeqObj* seq = DP(HVQM4SeqObj, VH_SEQ);
    HVQM4VideoInfo* info = DP(HVQM4VideoInfo, VH_INFO);
    memset(gmem_host(VH_SEQ), 0, VH_IMG_FIN - VH_SEQ);
    memcpy(info, cab + 0x34, 6);
    HVQM4InitDecoder();
    HVQM4InitSeqObj(seq, info);
    u32 bs = HVQM4BuffSize(seq);
    if (bs > VH_WB_MAX) return fprintf(stderr, "video: HVQM4BuffSize = 0x%x\n", bs), -1;
    HVQM4SetBuffer(seq, gmem_host(VH_WB));
    return 0;
}
/* fn_800CB8CC con el fotograma ya en la zona (T8.21, D): b = {pasada (+0x3F4), presente (+0x3F8), futura (+0x3FC)}. Antes de un I o un
 * P, pasada ↔ futura; I → DecodeIpic(presente); P → DecodePpic(presente, pasada); B → DecodeBpic(presente, pasada, futura); tras un I o
 * un P, presente ↔ futura. Devuelve la dirección donde quedó el fotograma. (La validez de cada imagen no se modela: desde un I siempre
 * hay pasada; el reproductor no decodificaría un P sin ella.) */
static u32 decodifica(int tipo, u32 b[3]) {
    HVQM4SeqObj* seq = DP(HVQM4SeqObj, VH_SEQ);
    u8* frame = gmem_host(VH_FRAME);
    u32 x, dst;
    if (tipo != 0x30) x = b[0], b[0] = b[2], b[2] = x;
    dst = b[1];
    if (tipo == 0x10) HVQM4DecodeIpic(seq, frame + 4, gmem_host(b[1]));
    else if (tipo == 0x20) HVQM4DecodePpic(seq, frame + 4, gmem_host(b[1]), gmem_host(b[0]));
    else HVQM4DecodeBpic(seq, frame + 4, gmem_host(b[1]), gmem_host(b[0]), gmem_host(b[2]));
    if (tipo != 0x30) x = b[1], b[1] = b[2], b[2] = x;
    return dst;
}

#define VH_MAXLIN 10 /* líneas de fotogramas distintos por fichero (tras el primero de un GOP, los demás P suelen arrastrarlo) */

/* un fichero: devuelve el número de fotogramas distintos (o -1 si no se puede leer) */
static int un_fichero(AuIso* iso, int nf, const VhOpc* o, int* tot) {
    const char* nom = VH_NOMBRES[nf];
    u32 off, tam;
    u8 cab[0x44];
    if (busca_fst(iso, nom, &off, &tam) != 0) return fprintf(stderr, "video: movie/%s.h4m no está en el FST\n", nom), -1;
    if (au_iso_leer(iso, off, 0x44, cab) != 0 || memcmp(cab, "HVQM4 1.5", 9) != 0)
        return fprintf(stderr, "video: movie/%s.h4m no es HVQM4 1.5\n", nom), -1;
    u32 w = (u32)cab[0x34] << 8 | cab[0x35], h = (u32)cab[0x36] << 8 | cab[0x37];
    u32 wc = w / cab[0x38], hc = h / cab[0x39], ny = w * h, nc = wc * hc;
    if (ny + 2 * nc > VH_OUT_MAX) return fprintf(stderr, "video: %s: %ux%u no cabe\n", nom, w, h), -1;
    VhFich x;
    if (indexa(iso, off, cab, &x) != 0) return suelta(&x), -1;
    u8* frame = gmem_host(VH_FRAME);
    /* qué fotogramas: todos en orden (por defecto; los N primeros con --hasta), el GOP del I de en medio (--uno) o solo los I (T8.20) */
    u32 desde = 0, hasta = x.nv;
    if (o->uno && !o->solo_i) {
        u32 k = x.ni / 2;
        desde = x.i_v[k], hasta = k + 1 < x.ni ? x.i_v[k + 1] : x.nv;
    }
    if (o->hasta >= 0 && (u32)o->hasta < hasta) hasta = (u32)o->hasta;
    int dist = 0, hechos = 0, lin = 0;
    u32 b[3] = {VH_OUT, VH_OUT, VH_OUT}, i_act = desde, primero = 0xFFFFFFFFu;
    for (u32 v = desde; v < hasta; v++) {
        int tipo = x.v_tipo[v];
        if (tipo == 0x10) i_act = v;
        if (o->solo_i) {
            if (tipo != 0x10 || (o->uno && v != x.i_v[x.ni / 2])) continue;
            if (!o->seguido || hechos == 0)
                if (api(cab) != 0) return suelta(&x), -1;
            b[0] = VH_IMG1, b[1] = VH_OUT, b[2] = VH_IMG2; /* cada I en img0, como en T8.20 */
        } else if (v == desde) { /* como el reproductor: el estado desde cero al empezar el fichero (o el GOP de --uno) */
            if (api(cab) != 0) return suelta(&x), -1;
            b[0] = VH_IMG1, b[1] = VH_OUT, b[2] = VH_IMG2;
        }
        memset(frame, 0, VH_FRAME_MAX); /* el relleno tras el fotograma (getBit/getByte leen hasta 3 B de más) */
        if (au_iso_leer(iso, off + x.v_off[v], x.v_tam[v], frame) != 0) return suelta(&x), -1;
        u32 img = decodifica(tipo, b);
        u8* out = gmem_host(img);
        hechos++;
        char s[3][41];
        u32 fv[3];
        sha1_hex(out, ny, s[0]), sha1_hex(out + ny, nc, s[1]), sha1_hex(out + ny + nc, nc, s[2]);
        fv[0] = fnv_pal(out, ny), fv[1] = fnv_pal(out + ny, nc), fv[2] = fnv_pal(out + ny + nc, nc);
        const VhRef* r = busca_ref(&o->tabla, nom, v);
        int igual = r != NULL;
        for (int q = 0; q < 3 && r; q++) igual &= !strcmp(r->sha[q], s[q]) && r->fnv[q] == fv[q];
        const char* tt = tipo == 0x10 ? "I" : tipo == 0x20 ? "P" : "B";
        if (!igual) {
            dist++;
            if (primero == 0xFFFFFFFFu) primero = v;
            if (lin++ < VH_MAXLIN) {
                printf("  %s idx %u (%s, %u tras su I): %s; port Y %.8s U %.8s V %.8s", nom, v, tt, v - i_act,
                       r ? "DISTINTO" : "SIN FILA EN LA REFERENCIA", s[0], s[1], s[2]);
                if (r) {
                    printf("; referencia Y %.8s U %.8s V %.8s; planos distintos:", r->sha[0], r->sha[1], r->sha[2]);
                    for (int q = 0; q < 3; q++)
                        if (strcmp(r->sha[q], s[q])) printf(" %c", "YUV"[q]);
                }
                printf("\n");
                if (o->volcar) {
                    char rv[PATH_MAX];
                    snprintf(rv, sizeof rv, "%s/%s_%u.port.yuv", o->volcar, nom, v);
                    FILE* fo = fopen(rv, "wb");
                    if (!fo || fwrite(out, 1, ny + 2 * nc, fo) != ny + 2 * nc) fprintf(stderr, "video: no se puede escribir %s\n", rv);
                    if (fo) fclose(fo);
                }
                if (o->asmv) primer_distinto(o->asmv, nom, v, out, w, h, wc, hc);
            }
        } else if (o->verbose)
            printf("  %s idx %u (%s, %u tras su I): igual (Y %.8s U %.8s V %.8s)\n", nom, v, tt, v - i_act, s[0], s[1], s[2]);
        fflush(stdout);
    }
    if (lin > VH_MAXLIN) printf("  %s: … y %d fotogramas distintos más\n", nom, lin - VH_MAXLIN);
    printf("video: %s: %d/%d fotogramas iguales a la referencia%s", nom, hechos - dist, hechos,
           o->solo_i ? (o->seguido ? " (solo los I, seguidos)" : " (solo los I)") : o->uno ? " (un GOP, en orden)" : " (en orden)");
    if (primero != 0xFFFFFFFFu) printf("; el primero distinto, idx %u", primero);
    printf("\n");
    *tot += hechos;
    suelta(&x);
    return dist;
}

static int uso(void) {
    fprintf(stderr, "uso: scon4-core video comprobar ISO [--ref TSV] [--fichero Tomy|opening|ending|8ing]… [--uno] [--hasta N] "
                    "[--solo-i [--seguido]] [--volcar DIR] [--asm-volcado DIR] [-v]\n"
                    "     scon4-core video audio ISO …   (el audio del vídeo: src/core/video_audio.c)\n");

    return 2;
}

int scon4_video_main(int argc, char** argv) {
    VhOpc o = {"build/hvqm4_ref/fotogramas.tsv", 0, 0, 0, 0, -1, NULL, NULL, {NULL, 0}};
    const char* isop = NULL;
    int quiero[4] = {0}, alguno = 0;
    if (argc >= 2 && strcmp(argv[1], "audio") == 0) return scon4_video_audio(argc, argv); /* RKO (23/11/26 10:30) — T8.21 (D): la orden de E */
    if (argc >= 2 && strcmp(argv[1], "reproductor") == 0) return scon4_video_repro(argc, argv); /* RKO (23/11/26 14:01) — T8.22 (D): src/core/video_repro.c */
    if (argc < 2 || strcmp(argv[1], "comprobar") != 0) return uso();
    for (int i = 2; i < argc; i++) {
        if (!strcmp(argv[i], "--ref") && i + 1 < argc) o.ref = argv[++i];
        else if (!strcmp(argv[i], "--uno")) o.uno = 1;
        else if (!strcmp(argv[i], "--solo-i")) o.solo_i = 1;
        else if (!strcmp(argv[i], "--seguido")) o.seguido = 1;
        else if (!strcmp(argv[i], "--hasta") && i + 1 < argc) o.hasta = strtol(argv[++i], NULL, 10);
        else if (!strcmp(argv[i], "-v")) o.verbose = 1;
        else if (!strcmp(argv[i], "--volcar") && i + 1 < argc) o.volcar = argv[++i];
        else if (!strcmp(argv[i], "--asm-volcado") && i + 1 < argc) o.asmv = argv[++i];
        else if (!strcmp(argv[i], "--fichero") && i + 1 < argc) {
            const char* n = argv[++i];
            int k = -1;
            for (int q = 0; q < 4; q++)
                if (!strcmp(n, VH_NOMBRES[q])) k = q;
            if (k < 0) return fprintf(stderr, "video: --fichero %s (Tomy, opening, ending, 8ing)\n", n), 2;
            quiero[k] = alguno = 1;
        } else if (argv[i][0] != '-' && !isop) isop = argv[i];
        else return uso();
    }
    if (!isop) return uso();
    if (o.seguido && !o.solo_i) return fprintf(stderr, "video: --seguido es de --solo-i (sin él, los fotogramas ya van seguidos)\n"), 2;
    if (!alguno) quiero[0] = quiero[1] = quiero[2] = quiero[3] = 1;
    if (access(isop, R_OK) != 0) return fprintf(stderr, "video: sin la ISO %s: no se comprueba nada\n", isop), 77;
    if (lee_ref(&o.tabla, o.ref) != 0) return fprintf(stderr, "video: sin la referencia %s (tools/hvqm4/oraculo.sh): no se comprueba nada\n", o.ref), 77;
    if (o.volcar && !destino_valido(o.volcar)) return 2;
    /* las funciones con C (si no, el stub débil de scon4_gen): las 21 de T8.20 y, salvo --solo-i, las 15 de los P/B de T8.21 */
    int faltan = 0, nfun = o.solo_i ? 21 : 36;
    for (int i = 0; i < nfun; i++) {
        const GuestFn* g = gfn_by_guest(VH_FUNCS[i].a);
        if (!g || gfn_is_unimpl(g)) {
            if (!faltan) fprintf(stderr, "video: faltan funciones con C del port:");
            fprintf(stderr, " %s", VH_FUNCS[i].n);
            faltan++;
        }
    }
    if (faltan)
        return fprintf(stderr, " (%d de %d); el asm del juego se comprueba con `tools/ppcdiff.py FUNC --mode hvqm4 --mode-opt "
                               "todos=seguido`\n", faltan, nfun),
               3;
    BootState bs;
    if (gmem_init() != 0 || boot_from_iso(isop, &bs) != 0) return fprintf(stderr, "video: no arranca la ISO %s\n", isop), 2;
    AuIso iso;
    if (au_iso_abrir(&iso, isop) != 0) return fprintf(stderr, "video: no se abre %s\n", isop), 2;
    int dist = 0, tot = 0, err = 0;
    for (int k = 0; k < 4; k++) {
        if (!quiero[k]) continue;
        int d = un_fichero(&iso, k, &o, &tot);
        if (d < 0) err = 1;
        else dist += d;
    }
    au_iso_cerrar(&iso);
    free(o.tabla.r);
    printf("video comprobar: %d/%d fotogramas iguales a la referencia (%s)\n", tot - dist, tot, o.ref);
    return err ? 2 : dist ? 1 : 0;
}
