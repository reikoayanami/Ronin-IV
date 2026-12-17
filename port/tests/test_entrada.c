/* RKO (22/10/26 20:30) — T7.3: el módulo de entrada sin SDL (port/src/input): conversión a GameCube (puerta octogonal,
 * zona muerta, SOCD, gatillos), filas en el formato de padgen.py, mandos.ini (lectura, errores con su línea, perfiles y su
 * prioridad, atajos con Back) y la reescritura de una sección conservando el resto. Argumento: carpeta para ficheros de
 * prueba (dentro de build/). */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>

#include "gcpad.h"
#include "guion.h"
#include "mandos.h"

static int fallos;
#define CHECK(c)                                                                         \
    do {                                                                                 \
        if (!(c)) fprintf(stderr, "FALLO %s:%d: %s\n", __FILE__, __LINE__, #c), fallos++; \
    } while (0)

static void stick(double x, double y, double dz, int oct, int esx, int esy) {
    GcAjusteStick a = {dz, 0.95, GC_RADIO_STICK, oct};
    int8_t sx, sy;
    gc_stick_analogico(x, y, &a, &sx, &sy);
    if (sx != esx || sy != esy) {
        fprintf(stderr, "FALLO stick(%g, %g) = %d,%d; se esperaba %d,%d\n", x, y, sx, sy, esx, esy);
        fallos++;
    }
}

static void prueba_conversion(void) {
    GcAjusteStick a = {0.05, 0.95, GC_RADIO_STICK, 1}, c = {0.05, 0.95, GC_RADIO_C, 1};
    int8_t sx, sy;

    /* la tabla de docs/f7/mando.md §2.5 (con zona muerta 5 %) y las cifras de Dolphin */
    stick(1.0, 0.0, 0.05, 1, 101, 0);
    stick(0.0, 1.0, 0.05, 1, 0, 101);
    stick(-1.0, 0.0, 0.05, 1, -101, 0);
    stick(0.70710678, 0.70710678, 0.05, 1, 71, 71);
    stick(1.0, 1.0, 0.05, 1, 71, 71);          /* esquina cuadrada */
    stick(0.92387953, 0.38268343, 0.05, 1, 86, 36); /* 22,5° */
    stick(0.04, 0.0, 0.05, 1, 0, 0);           /* dentro de la zona muerta */
    stick(0.5, 0.0, 0.05, 1, 51, 0);           /* (0,5 − 0,05) / 0,9 × 101 = 50,5 → 51 */
    stick(0.70710678, 0.70710678, 0.05, 0, 71, 71); /* círculo: 101 × 0,7071 = 71,4 */
    stick(0.92387953, 0.38268343, 0.05, 0, 93, 39);
    gc_stick_digital(1, 0, &a, &sx, &sy); CHECK(sx == 101 && sy == 0);
    gc_stick_digital(1, 1, &a, &sx, &sy); CHECK(sx == 71 && sy == 71);
    gc_stick_digital(-1, -1, &a, &sx, &sy); CHECK(sx == -71 && sy == -71);
    gc_stick_digital(0, -1, &a, &sx, &sy); CHECK(sx == 0 && sy == -101);
    gc_stick_digital(0, 1, &c, &sx, &sy); CHECK(sx == 0 && sy == 92); /* stick C: 92 (0,7221375 × 127) */
    /* ida y vuelta (el mando virtual de las pruebas): todo valor del stick sale igual */
    {
        int malos = 0;
        for (int x = -101; x <= 101; x++)
            for (int y = -101; y <= 101; y++) {
                int16_t ax, ay;
                int8_t bx, by;
                double nx, ny;
                gc_stick_inverso((int8_t)x, (int8_t)y, &a, &ax, &ay);
                nx = ax / 32767.0, ny = -ay / 32767.0;
                gc_stick_analogico(nx, ny, &a, &bx, &by);
                /* solo los valores que la puerta puede dar (dentro del octágono y fuera de la zona muerta) */
                if ((x || y) && (bx != x || by != y)) {
                    double r = gc_raiz((double)x * x + (double)y * y);
                    int8_t gx, gy;
                    gc_stick_digital(0, 0, &a, &gx, &gy);
                    if (r > 101.0 || r < 6.0) continue; /* fuera de la puerta o en la zona muerta */
                    {
                        /* dentro de la puerta: tiene que volver igual */
                        GcAjusteStick b = a;
                        int8_t px, py;
                        gc_stick_analogico(x / r, y / r, &b, &px, &py); /* radio de la puerta en esa dirección */
                        if ((double)px * px + (double)py * py + 2 < r * r) continue;
                    }
                    malos++;
                    if (malos < 5) fprintf(stderr, "  ida y vuelta: %d,%d → %d,%d\n", x, y, bx, by);
                }
            }
        CHECK(malos == 0);
    }
    {
        GcSocd s = {0, 0, 0};
        CHECK(gc_socd(&s, 1, 1, 0) == 0);  /* neutro */
        memset(&s, 0, sizeof s);
        CHECK(gc_socd(&s, 1, 0, 1) == -1); /* izquierda… */
        CHECK(gc_socd(&s, 1, 1, 1) == 1);  /* …y después derecha: gana la última */
        CHECK(gc_socd(&s, 1, 0, 1) == -1);
    }
    CHECK(gc_raiz(2.0) > 1.41421356 && gc_raiz(2.0) < 1.41421357);
    CHECK(gc_raiz(1e-6) > 0.000999 && gc_raiz(1e-6) < 0.001001);
}

static void prueba_fila(void) {
    GcPad p[4], q[4];
    EntradaFila f;

    for (int i = 0; i < 4; i++) gc_reposo(&p[i], i == 0);
    p[0].boton = GC_B, p[0].sx = 101;
    gc_fila(p, &f);
    /* B+→ de padgen.py: 02006500; puertos 2-4 sin mando: 0000ff00; estado 0x80000000 */
    CHECK(f.w[0] == 0x02006500u && f.w[1] == 0 && f.w[2] == 0);
    CHECK(f.w[5] == 0x0000ff00u && f.w[8] == 0x0000ff00u && f.w[11] == 0x0000ff00u && f.w[12] == 0x80000000u);
    p[0].boton = GC_L, p[0].sx = 71, p[0].sy = 71, p[0].tl = 255;
    p[1].err = 0;
    gc_fila(p, &f);
    CHECK(f.w[0] == 0x00404747u && f.w[1] == 0x0000ff00u && f.w[12] == 0xC0000000u && f.w[5] == 0);
    gc_de_fila(&f, q);
    CHECK(!memcmp(p, q, sizeof p));
}

static const char* INI =
    "# comentario\n"
    "[general]\n"
    "socd = neutro   # en línea\n"
    "puerta = octógono\n"
    "vibracion = no\n"
    "[atajos]\n"
    "pausa = tecla:F1 | back+start\n"
    "grabar = b8+b9\n"
    "[perfil \"8BitDo\"]\n"
    "dispositivo = 2dc8:310b\n"
    "tipo = gamepad\n"
    "A = sur\nB = oeste\nZ = rb\nL = lt | lb\nSTART = start\n"
    "stick = izq\nstick.arriba = cruceta.arriba\nstick.derecha = cruceta.derecha\nc = der\n"
    "L.analógico = lt\n"
    "zona_muerta = 10%\n"
    "[perfil \"8BitDo P2\"]\n"
    "dispositivo = 2dc8:310b\njugador = 2\nA = este\n"
    "[perfil \"por guid\"]\n"
    "guid = 0300f6b6c82d00000b31000014010000\nA = norte\n"
    "[perfil \"arcade\"]\n"
    "nombre = arcade\n"
    "tipo = joystick\n"
    "stick.arriba = h0.arriba | a1-\nstick.abajo = h0.abajo | a1+\nstick.izquierda = h0.izquierda | a0-\n"
    "stick.derecha = h0.derecha | a0+\nA = b2\nSTART = b9\nL.analogico = a2\n"
    "[perfil \"genérico\"]\n"
    "tipo = joystick\nA = b0\n"
    "[jugador.1]\n"
    "dispositivo = 2dc8:310b\n"
    "[jugador.2]\n"
    "perfil = \"8BitDo P2\"\n"
    "[perfil \"malo\"]\n"
    "A = nada_de_esto\n"          /* línea 48: entrada desconocida */
    "stick = sur\n"               /* 49: no sirve para el stick */
    "Q = sur\n"                   /* 50: destino desconocido */
    "zona_muerta = mucho\n"       /* 51 */
    "sin igual\n"                 /* 52 */
    "[jugador.7]\n";              /* 53 */

static void prueba_ini(const char* carpeta) {
    static Mandos m;
    char err[4096] = {0};
    FILE* fe;
    char ruta[1024];
    Identidad id8 = {0x2dc8, 0x310b, "0300f6b6c82d00000b31000014010000", "8BitDo Ultimate 2 Wireless Controller", "", TIPO_GAMEPAD};
    Identidad otro8 = id8, arcade = {0x0079, 0x0006, "03000000790000000600000010010000", "Generic Arcade Stick", "", TIPO_JOYSTICK};
    Identidad xbox = {0x045e, 0x028e, "030000005e0400008e02000014010000", "Xbox 360 Controller", "", TIPO_GAMEPAD};
    Identidad raro = {0x1234, 0x5678, "", "Cosa rara", "", TIPO_JOYSTICK};
    const Perfil* p;

    snprintf(ruta, sizeof ruta, "%s/errores.txt", carpeta);
    fe = fopen(ruta, "w+");
    mandos_defecto(&m);
    CHECK(mandos_leer_texto(&m, "prueba.ini", INI, fe) == 0);
    rewind(fe);
    CHECK(fread(err, 1, sizeof err - 1, fe) > 0);
    fclose(fe);
    CHECK(m.nerrores == 6);
    CHECK(strstr(err, "prueba.ini:48:") && strstr(err, "prueba.ini:49:") && strstr(err, "prueba.ini:50:"));
    CHECK(strstr(err, "prueba.ini:51:") && strstr(err, "prueba.ini:52:") && strstr(err, "prueba.ini:53:"));
    if (m.nerrores != 6) fprintf(stderr, "%s", err);
    CHECK(m.nperfiles == 6 && m.socd_ultimo == 0 && m.octogono == 1 && m.vibracion == 0);
    CHECK(m.natajos[A_PAUSA] == 2 && m.atajos[A_PAUSA][1].mod.tipo == E_GP_BOTON && m.atajos[A_PAUSA][1].mod.idx == GPB_BACK);
    CHECK(m.natajos[A_GRABAR] == 1 && m.atajos[A_GRABAR][0].mod.tipo == E_JS_BOTON && m.atajos[A_GRABAR][0].e.idx == 9);
    CHECK(m.jugador[0].fijo && m.jugador[0].filtro.vid == 0x2dc8 && !strcmp(m.jugador[1].perfil, "8BitDo P2"));
    p = &m.perfiles[0];
    CHECK(p->zona_muerta > 0.0999 && p->zona_muerta < 0.1001 && p->nasig[D_L] == 2 && p->nasig[D_L_ANALOGICO] == 1);
    /* prioridad: [jugador.N] perfil > guid > dispositivo+jugador > dispositivo > nombre > tipo > de serie */
    CHECK(!strcmp(mandos_perfil_de(&m, &id8, 1)->nombre, "por guid"));
    otro8.guid[0] = 'f'; /* otro GUID (la suma del nombre cambia con el modo): manda el VID:PID */
    CHECK(!strcmp(mandos_perfil_de(&m, &otro8, 1)->nombre, "8BitDo"));
    CHECK(!strcmp(mandos_perfil_de(&m, &otro8, 2)->nombre, "8BitDo P2"));
    CHECK(!strcmp(mandos_perfil_de(&m, &arcade, 0)->nombre, "arcade"));
    CHECK(!strcmp(mandos_perfil_de(&m, &raro, 0)->nombre, "genérico"));
    CHECK(mandos_perfil_de(&m, &xbox, 0) == mandos_perfil_defecto(TIPO_GAMEPAD));
    {
        Mandos* v = calloc(1, sizeof *v);
        mandos_defecto(v);
        CHECK(mandos_perfil_de(v, &raro, 0) == NULL); /* en crudo y sin perfil: nada */
        free(v);
    }
    {
        static Mandos m3; /* un atajo vacío lo quita, sin error */
        mandos_defecto(&m3);
        mandos_leer_texto(&m3, "v", "[atajos]\nvisor =\npausa = tecla:F1\n", stderr);
        CHECK(m3.nerrores == 0 && m3.natajos[A_VISOR] == 0 && m3.natajos[A_PAUSA] == 1 && m3.natajos[A_AVANCE] == 3);
    }
    /* RKO (22/10/26 21:10) — T7.3 (rev-entrada): «nan» no es un porcentaje (strtod lo aceptaba y la zona muerta NaN daba el
     * stick a fondo con cualquier ruido), y un # entre comillas no es un comentario (el asistente nombra el perfil con el
     * nombre del dispositivo: «[perfil "Pad #2"]» quedaba cortado y el fichero recién escrito no se leía). */
    {
        static Mandos m4;
        mandos_defecto(&m4);
        mandos_leer_texto(&m4, "r", "[perfil \"Pad #2\"]   # comentario\nA = sur # otro\nzona_muerta = nan\n"
                                    "saturacion = NaN%\numbral = 50%\n", stderr); /* 2 errores esperados en stderr */
        CHECK(m4.nperfiles == 1 && m4.nerrores == 2 && !strcmp(m4.perfiles[0].nombre, "Pad #2"));
        CHECK(m4.perfiles[0].zona_muerta == 0.05 && m4.perfiles[0].saturacion == 0.95 && m4.perfiles[0].nasig[D_A] == 1);
    }
    /* RKO (23/10/26 16:21) — T7.4: pausa de serie = tecla:F1 | toque:back; «toque:back+rb» no vale; «toque:a1+» sí */
    {
        static Mandos m6;
        mandos_defecto(&m6);
        /* RKO (12/11/26 20:27) — T7.21b (sesión): el toque de Back pasa de «pausa» a «menu» (tecla:F10 | en_pausa:start | toque:back) */
        CHECK(m6.natajos[A_PAUSA] == 1 && !m6.atajos[A_PAUSA][0].toque);
        CHECK(m6.natajos[A_MENU] == 3 && m6.atajos[A_MENU][2].toque && m6.atajos[A_MENU][2].e.tipo == E_GP_BOTON &&
              m6.atajos[A_MENU][2].mod.tipo == E_NADA && m6.atajos[A_MENU][1].en_pausa);
        CHECK(m6.natajos[A_AVANCE] == 3 && m6.atajos[A_AVANCE][2].en_pausa && m6.atajos[A_GRABAR][2].en_pausa);
        mandos_leer_texto(&m6, "t", "[atajos]\npausa = toque:back+rb\navance = toque:a1+ | back+rb\n", stderr); /* 1 error */
        CHECK(m6.nerrores == 1 && m6.natajos[A_AVANCE] == 2 && m6.atajos[A_AVANCE][0].toque &&
              m6.atajos[A_AVANCE][0].e.tipo == E_JS_EJE && !m6.atajos[A_AVANCE][1].toque);
    }
    /* RKO (23/10/26 15:55) — T7.4: [general] acorde = 0-10 (frames que START espera a Back); 3 por defecto */
    {
        static Mandos m5;
        mandos_defecto(&m5);
        CHECK(m5.acorde == 3);
        mandos_leer_texto(&m5, "a", "[general]\nacorde = 0\n", stderr);
        CHECK(m5.nerrores == 0 && m5.acorde == 0);
        mandos_leer_texto(&m5, "a", "[general]\nacorde = 11\nacorde = 2x\nacorde = -1\n", stderr); /* 3 errores esperados */
        CHECK(m5.nerrores == 3 && m5.acorde == 0);
    }
    /* texto de un perfil → se vuelve a leer igual */
    {
        char t1[4096], t2[4096], ini[4200];
        static Mandos m2;
        mandos_perfil_txt(&m.perfiles[3], t1, sizeof t1);
        snprintf(ini, sizeof ini, "[perfil \"x\"]\n%s", t1);
        mandos_defecto(&m2);
        mandos_leer_texto(&m2, "x", ini, stderr);
        CHECK(m2.nerrores == 0 && m2.nperfiles == 1);
        mandos_perfil_txt(&m2.perfiles[0], t2, sizeof t2);
        CHECK(!strcmp(t1, t2));
        if (strcmp(t1, t2)) fprintf(stderr, "--- 1\n%s--- 2\n%s", t1, t2);
    }
}

static void prueba_evaluar(void) {
    static Mandos m;
    const Perfil* g;
    EstadoDisp s;
    EstadoPerfil ep;
    GcPad p;
    Entrada sup[16];
    int ns;
    uint32_t at;

    mandos_defecto(&m);
    g = mandos_perfil_defecto(TIPO_GAMEPAD);
    memset(&s, 0, sizeof s), memset(&ep, 0, sizeof ep);
    s.gamepad = 1;
    s.gp_boton[GPB_SUR] = 1;
    mandos_evaluar(&m, g, &s, &ep, NULL, 0, &p);
    CHECK(p.boton == GC_A && p.sx == 0 && p.err == 0);
    s.gp_boton[GPB_SUR] = 0;
    s.gp_eje[GPE_LT] = 32767; /* gatillo a fondo: L digital y 255 */
    s.gp_eje[GPE_RT] = 16384; /* a medias: solo analógico */
    mandos_evaluar(&m, g, &s, &ep, NULL, 0, &p);
    CHECK(p.boton == GC_L && p.tl == 255 && p.tr == 127);
    s.gp_eje[GPE_LT] = s.gp_eje[GPE_RT] = 0;
    s.gp_boton[GPB_LB] = 1; /* L = lt | lb: el botón también da 255 */
    mandos_evaluar(&m, g, &s, &ep, NULL, 0, &p);
    CHECK(p.boton == GC_L && p.tl == 255);
    s.gp_boton[GPB_LB] = 0;
    s.gp_eje[GPE_IZQ_X] = 32767;
    mandos_evaluar(&m, g, &s, &ep, NULL, 0, &p);
    CHECK(p.sx == 101 && p.sy == 0);
    s.gp_eje[GPE_IZQ_X] = 23170, s.gp_eje[GPE_IZQ_Y] = -23170; /* SDL: y negativa = arriba */
    mandos_evaluar(&m, g, &s, &ep, NULL, 0, &p);
    CHECK(p.sx == 71 && p.sy == 71);
    /* la cruceta manda sobre el stick analógico, con SOCD neutro */
    s.gp_boton[GPB_CRUCETA_IZQUIERDA] = s.gp_boton[GPB_CRUCETA_DERECHA] = 1;
    mandos_evaluar(&m, g, &s, &ep, NULL, 0, &p);
    CHECK(p.sx == 0 && p.sy == 0);
    s.gp_boton[GPB_CRUCETA_IZQUIERDA] = 0, s.gp_boton[GPB_CRUCETA_ARRIBA] = 1;
    mandos_evaluar(&m, g, &s, &ep, NULL, 0, &p);
    CHECK(p.sx == 71 && p.sy == 71);
    memset(s.gp_boton, 0, sizeof s.gp_boton), memset(s.gp_eje, 0, sizeof s.gp_eje);
    s.gp_eje[GPE_DER_Y] = -32767; /* C arriba: 92 */
    mandos_evaluar(&m, g, &s, &ep, NULL, 0, &p);
    CHECK(p.cx == 0 && p.cy == 92);
    s.gp_eje[GPE_DER_Y] = 0;
    /* RKO (23/10/26 16:21) — T7.4: de serie la pausa es un toque de Back (antes Back+Start): Back+Start ya no es un atajo y
     * START llega al juego; Back solo se dispara al soltarlo, y Back con otro botón a la vez no es un toque */
    s.gp_boton[GPB_START] = 1;
    at = mandos_atajos(&m, &s, sup, &ns, 16);
    mandos_evaluar(&m, g, &s, &ep, sup, ns, &p);
    CHECK(at == 0 && ns == 0 && p.boton == GC_START);
    s.gp_boton[GPB_BACK] = 1;
    at = mandos_atajos(&m, &s, sup, &ns, 16);
    mandos_evaluar(&m, g, &s, &ep, sup, ns, &p);
    /* RKO (24/11/26 19:36) — T8.27 (A): Back+Start vuelve a ser un atajo de serie, «salir» (cuenta mantenido 2 s: entrada_sdl.c): con Back pulsado, START no
     * llega al juego; y sin la espera de START (acorde), que es solo para los atajos que cuentan al momento */
    CHECK(at == (1u << A_SALIR) && p.boton == 0);
    CHECK(!mandos_start_en_atajo(&m, g));
    {
        EstadoToques t;
        memset(&t, 0, sizeof t);
        s.gp_boton[GPB_START] = 0;
        CHECK(mandos_toques(&m, &s, 0, &t) == 0); /* Back pulsado: nada */
        s.gp_boton[GPB_BACK] = 0;
        CHECK(mandos_toques(&m, &s, 0, &t) == (1u << A_MENU)); /* al soltar: menú (pausa sin ventana), un frame; RKO (12/11/26 20:27) — T7.21b */
        CHECK(mandos_toques(&m, &s, 0, &t) == 0);
        s.gp_boton[GPB_BACK] = 1, s.gp_boton[GPB_START] = 1;
        CHECK(mandos_toques(&m, &s, 0, &t) == 0);
        s.gp_boton[GPB_BACK] = 0, s.gp_boton[GPB_START] = 0;
        CHECK(mandos_toques(&m, &s, 0, &t) == 0); /* Back con Start a la vez: no es un toque */
        s.gp_boton[GPB_BACK] = 1;
    }
    s.gp_boton[GPB_START] = 0, s.gp_boton[GPB_RB] = 1; /* Back+RB: avance, y RB (Z) no va al juego */
    at = mandos_atajos(&m, &s, sup, &ns, 16);
    mandos_evaluar(&m, g, &s, &ep, sup, ns, &p);
    CHECK(at == (1u << A_AVANCE) && p.boton == 0);
    /* en crudo: hat y medio eje respecto al reposo (gatillo que reposa en −32768) */
    {
        static Mandos m2;
        const Perfil* a;
        Identidad ar = {0x0079, 0x0006, "", "Arcade", "", TIPO_JOYSTICK};
        mandos_defecto(&m2);
        mandos_leer_texto(&m2, "a", "[perfil \"a\"]\ndispositivo = 0079:0006\ntipo = joystick\n"
                                    "stick.arriba = h0.arriba | a1-\nstick.derecha = h0.derecha | a0+\n"
                                    "stick.izquierda = h0.izquierda\nA = b2\nR = a2+\nR.analogico = a2\n", stderr);
        a = mandos_perfil_de(&m2, &ar, 0);
        CHECK(a && a->tipo == TIPO_JOYSTICK);
        memset(&s, 0, sizeof s), memset(&ep, 0, sizeof ep);
        s.nbotones = 12, s.nhats = 1, s.nejes = 3;
        s.js_reposo[2] = -32768, s.js_eje[2] = -32768;
        s.js_hat[0] = 1 | 2; /* ↗ */
        s.js_boton[2] = 1;
        mandos_evaluar(&m2, a, &s, &ep, NULL, 0, &p);
        CHECK(p.boton == GC_A && p.sx == 71 && p.sy == 71 && p.tr == 0);
        s.js_hat[0] = 2 | 8; /* izquierda + derecha: SOCD neutro */
        s.js_eje[2] = -1000; /* gatillo algo menos de la mitad desde −32768: analógico 123, sin R digital (umbral 50 %) */
        mandos_evaluar(&m2, a, &s, &ep, NULL, 0, &p);
        CHECK(p.sx == 0 && p.tr == 123 && !(p.boton & GC_R));
        s.js_hat[0] = 0, s.js_eje[0] = 32767, s.js_eje[2] = 32767;
        mandos_evaluar(&m2, a, &s, &ep, NULL, 0, &p);
        CHECK(p.sx == 101 && (p.boton & GC_R) && p.tr == 255);
    }
}

static char* leer_todo(const char* ruta) {
    FILE* f = fopen(ruta, "rb");
    static char buf[65536];
    size_t n;
    if (!f) return NULL;
    n = fread(buf, 1, sizeof buf - 1, f);
    buf[n] = 0;
    fclose(f);
    return buf;
}

static void prueba_reescribir(const char* carpeta) {
    char ruta[1024];
    FILE* f;
    const char* t;

    snprintf(ruta, sizeof ruta, "%s/mandos.ini", carpeta);
    f = fopen(ruta, "w");
    fputs("# cabecera del usuario\n[general]\nsocd = neutro\n\n[perfil \"a\"]   # el mío\ndispositivo = 1111:2222\nA = sur\n"
          "B = este\n\n# --- jugadores ---\n[jugador.1]\ndispositivo = 1111:2222\n",
          f);
    fclose(f);
    /* RKO (12/11/26 20:31) — T7.21b (sesión): el comentario de la cabecera («# el mío») se conserva */
    CHECK(mandos_reescribir_seccion(ruta, "[perfil \"a\"]", "dispositivo = 1111:2222\nA = norte\n") == 0);
    t = leer_todo(ruta);
    CHECK(t && !strcmp(t, "# cabecera del usuario\n[general]\nsocd = neutro\n\n[perfil \"a\"]   # el mío\ndispositivo = 1111:2222\n"
                          "A = norte\n\n# --- jugadores ---\n[jugador.1]\ndispositivo = 1111:2222\n"));
    if (t && strstr(t, "A = norte") == NULL) fprintf(stderr, "%s", t);
    CHECK(mandos_reescribir_seccion(ruta, "[perfil \"b\"]", "A = sur\n") == 0);
    CHECK(mandos_reescribir_seccion(ruta, "[jugador.1]", "dispositivo = 3333:4444\n") == 0);
    t = leer_todo(ruta);
    CHECK(t && !strcmp(t, "# cabecera del usuario\n[general]\nsocd = neutro\n\n[perfil \"a\"]   # el mío\ndispositivo = 1111:2222\n"
                          "A = norte\n\n# --- jugadores ---\n[jugador.1]\ndispositivo = 3333:4444\n\n[perfil \"b\"]\nA = sur\n"));
    if (t && !strstr(t, "3333")) fprintf(stderr, "%s", t);
    {
        static Mandos m;
        CHECK(mandos_leer(&m, ruta, stderr) == 0 && m.nerrores == 0 && m.nperfiles == 2 && m.jugador[0].filtro.vid == 0x3333);
    }
    snprintf(ruta, sizeof ruta, "%s/nuevo.ini", carpeta);
    {
        int existia = (f = fopen(ruta, "r")) != NULL;
        if (f) fclose(f);
        if (existia && (f = fopen(ruta, "w")) != NULL) fclose(f); /* de una pasada anterior: se vacía (no se borra) */
        CHECK(mandos_reescribir_seccion(ruta, "[perfil \"c\"]", "A = sur\n") == 0);
        t = leer_todo(ruta);
        if (!existia) CHECK(t && t[0] == '#' && strstr(t, "\n\n[perfil \"c\"]\nA = sur\n")); /* nuevo: con cabecera */
        else CHECK(t && !strcmp(t, "\n[perfil \"c\"]\nA = sur\n"));                       /* vacío */
    }
}

static void prueba_guion(const char* carpeta) {
    char ruta[1024], *t;
    FILE* f;
    Guion g = {0};
    EntradaFila a, b;
    GcPad p[4];

    for (int i = 0; i < 4; i++) gc_reposo(&p[i], i == 0);
    gc_fila(p, &a);
    p[0].boton = GC_START;
    gc_fila(p, &b);
    snprintf(ruta, sizeof ruta, "%s/tabla.tsv", carpeta);
    f = fopen(ruta, "w");
    fputs("# comentario\n", f);
    guion_escribir_fila(f, 1, &a);
    guion_escribir_fila(f, 300, &b);
    fclose(f);
    t = leer_todo(ruta);
    CHECK(t && strstr(t, "00000001 00000000 00000000 00000000 00000000 00000000 0000ff00 00000000 00000000 0000ff00 "
                         "00000000 00000000 0000ff00 80000000\n"));
    guion_cargar(&g, ruta, "PRUEBA");
    CHECK(g.n == 2 && guion_ultimo(&g) == 300 && guion_buscar(&g, 2) == NULL);
    CHECK(guion_buscar(&g, 300) && !memcmp(guion_buscar(&g, 300), &b, sizeof b));
    CHECK(guion_anadir(&g, 300, &a) != 0); /* repetido */
    free(g.filas);
}

/* RKO (24/11/26 19:30) — T8.27 (C): el perfil de serie del mando de la Steam Deck (mandos_es_deck, mandos_perfil_deck): el real (28de:1205) y el
 * «Steam Virtual Gamepad» de Steam Input (28de:11ff, o solo por el nombre) lo reciben si mandos.ini no dice nada; un perfil del usuario manda;
 * es el de serie de gamepad con otro nombre; los botones traseros (pala1-4) y el panel táctil no hacen nada ni son atajos. */
static void prueba_deck(void) {
    static Mandos m, u;
    Identidad real = {0x28de, 0x1205, "", "Steam Deck", "", TIPO_GAMEPAD};
    Identidad virt = {0x28de, 0x11ff, "", "Steam Virtual Gamepad", "", TIPO_GAMEPAD};
    Identidad nom = {0x0000, 0x0000, "", "Steam Virtual Gamepad 2", "", TIPO_GAMEPAD};
    Identidad xbox = {0x045e, 0x028e, "", "Xbox 360 Controller", "", TIPO_GAMEPAD};
    Identidad tecl = {0x28de, 0x1205, "", "Steam Deck", "", TIPO_TECLADO};
    const Perfil *d, *g;
    EstadoDisp s;
    EstadoPerfil ep;
    EstadoToques t;
    GcPad p;
    Entrada sup[16];
    int ns;
    uint32_t at;

    mandos_defecto(&m);
    d = mandos_perfil_deck();
    g = mandos_perfil_defecto(TIPO_GAMEPAD);
    CHECK(d != g && !strcmp(d->nombre, "Steam Deck (de serie)") && d->tipo == TIPO_GAMEPAD);
    CHECK(mandos_es_deck(&real) && mandos_es_deck(&virt) && mandos_es_deck(&nom) && !mandos_es_deck(&xbox) && !mandos_es_deck(&tecl));
    CHECK(mandos_perfil_de(&m, &real, 1) == d && mandos_perfil_de(&m, &virt, 0) == d && mandos_perfil_de(&m, &nom, 2) == d);
    CHECK(mandos_perfil_de(&m, &xbox, 0) == g);
    /* las asignaciones del de serie de gamepad, y ninguna con las palas o el panel táctil */
    CHECK(!memcmp(d->asig, g->asig, sizeof d->asig) && !memcmp(d->nasig, g->nasig, sizeof d->nasig));
    for (int k = 0; k < D_NUM; k++)
        for (int j = 0; j < d->nasig[k]; j++)
            CHECK(!(d->asig[k][j].tipo == E_GP_BOTON && d->asig[k][j].idx >= GPB_PALA1 && d->asig[k][j].idx <= GPB_TOUCHPAD));
    /* palas y panel táctil pulsados (como llegan por HIDAPI, sin Steam): ni juego ni atajos ni toques */
    memset(&s, 0, sizeof s), memset(&ep, 0, sizeof ep), memset(&t, 0, sizeof t);
    s.gamepad = 1;
    s.gp_boton[GPB_PALA1] = s.gp_boton[GPB_PALA2] = s.gp_boton[GPB_PALA3] = s.gp_boton[GPB_PALA4] = s.gp_boton[GPB_TOUCHPAD] = 1;
    at = mandos_atajos(&m, &s, sup, &ns, 16);
    at |= mandos_toques(&m, &s, at, &t);
    mandos_evaluar(&m, d, &s, &ep, sup, ns, &p);
    CHECK(at == 0 && p.boton == 0 && p.sx == 0 && p.sy == 0 && p.cx == 0 && p.cy == 0 && p.tl == 0 && p.tr == 0);
    memset(s.gp_boton, 0, sizeof s.gp_boton);
    at = mandos_atajos(&m, &s, sup, &ns, 16);
    CHECK((at | mandos_toques(&m, &s, at, &t)) == 0);
    /* la disposición por posición: A abajo (sur), View = back (el toque abre el menú), Menu = start */
    s.gp_boton[GPB_SUR] = 1;
    mandos_evaluar(&m, d, &s, &ep, NULL, 0, &p);
    CHECK(p.boton == GC_A);
    s.gp_boton[GPB_SUR] = 0;
    s.gp_boton[GPB_BACK] = 1;
    at = mandos_atajos(&m, &s, sup, &ns, 16);
    CHECK(mandos_toques(&m, &s, at, &t) == 0);
    s.gp_boton[GPB_BACK] = 0;
    at = mandos_atajos(&m, &s, sup, &ns, 16);
    CHECK(mandos_toques(&m, &s, at, &t) & (1u << A_MENU));
    /* un perfil del usuario (aquí el genérico de gamepad) manda sobre el de serie de la Deck */
    CHECK(mandos_leer_texto(&u, "deck.ini", "[perfil \"mío\"]\ntipo = gamepad\nA = este\n", NULL) == 0 && u.nperfiles == 1);
    CHECK(!strcmp(mandos_perfil_de(&u, &real, 1)->nombre, "mío"));
}

int main(int argc, char** argv) {
    const char* carpeta = argc > 1 ? argv[1] : ".";
#ifdef _WIN32
    mkdir(carpeta);
#else
    mkdir(carpeta, 0755);
#endif
    prueba_conversion();
    prueba_fila();
    prueba_ini(carpeta);
    prueba_evaluar();
    prueba_reescribir(carpeta);
    prueba_guion(carpeta);
    prueba_deck(); /* RKO (24/11/26 19:30) — T8.27 (C) */
    if (fallos) {
        fprintf(stderr, "test_entrada: %d fallos\n", fallos);
        return 1;
    }
    printf("test_entrada: OK\n");
    return 0;
}
