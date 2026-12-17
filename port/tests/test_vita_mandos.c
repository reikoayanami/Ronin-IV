/* RKO (10/12/26 08:07) — T9.16b (B): «vita_mandos», los mandos reasignables de la Vita (port/src/vita/vita_mandos.h) en el PC, sin sceCtrl ni ImGui:
 *  1. el de serie (las 7 acciones) y lo que llega al juego con él = lo que da mandos_evaluar del PC con su perfil de serie de gamepad sobre el mismo
 *     mando (botón a botón, sticks, cruceta, modos ext2 0/1), y una tabla fija (Cruz → A …);
 *  2. MUTANTE dentro: con un mapeo cambiado, la misma secuencia de entradas da otras filas (cuenta > 0);
 *  3. vm_poner: intercambio, nunca una acción sin botón ni un botón en dos acciones (5000 cambios al azar);
 *  4. el fichero: no existe → de serie; ida y vuelta conservando el resto de mandos.ini; dos guardados seguidos; nada que guardar; fichero roto →
 *     de serie + aviso + .roto + uno nuevo bueno; perfiles que no valen (acción sin botón, Select, START sin Start, botón que la Vita no tiene);
 *  5. el asistente con pulsaciones simuladas: reposo de 150 ms, captura, repetido no vale, cruceta no hace nada, Select al soltar = mantener,
 *     Start = cancelar (todo como estaba), «asignar uno» con intercambio; Select y Start nunca acaban en una acción;
 *  6. la fuente «vivo»: la fila del puerto 1 = vm_pad del lector, puertos 2-4 sin mando o en reposo según la tabla.
 * Con el argumento «mutante» la tabla fija espera A en Círculo: la prueba TIENE que fallar (ctest: WILL_FAIL). Salida: <dir>/vita_mandos.txt */
#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>

#include "entrada.h"
#include "gcpad.h"
#include "mandos.h"
#include "vita_mandos.h"

/* entrada.c no se enlaza: solo hace falta su registro */
static const EntradaVivo* registrado;
void entrada_registrar_vivo(const EntradaVivo* v) { registrado = v; }

static int fallos, comprobaciones;
static FILE* sal;
static void chk(int c, int linea, const char* fmt, ...) {
    va_list ap;
    comprobaciones++;
    if (c) return;
    fallos++;
    fprintf(sal, "FALLO línea %d: ", linea);
    va_start(ap, fmt);
    vfprintf(sal, fmt, ap);
    va_end(ap);
    fputc('\n', sal);
}
#define CHECK(c, ...) chk(!!(c), __LINE__, __VA_ARGS__)

static char dir[512];
static void ruta(char* b, size_t n, const char* nombre) { snprintf(b, n, "%s/%s", dir, nombre); }
static void escribir(const char* r, const char* t) {
    FILE* f = fopen(r, "wb");
    if (f) fputs(t, f), fclose(f);
}
static char* leer(const char* r) {
    static char b[65536];
    FILE* f = fopen(r, "rb");
    size_t n = 0;
    b[0] = 0;
    if (f) n = fread(b, 1, sizeof b - 1, f), fclose(f);
    b[n] = 0;
    return b;
}
static int existe(const char* r) {
    struct stat st;
    return stat(r, &st) == 0;
}

/* el mando del PC equivalente, a mano: botones físicos de la Vita → EstadoDisp de gamepad (independiente de vm_estado_de_ctrl) */
enum { F_CRUZ = 1, F_CIRC = 2, F_CUAD = 4, F_TRI = 8, F_L1 = 16, F_R1 = 32, F_L2 = 64, F_R2 = 128, F_L3 = 256, F_R3 = 512, F_SEL = 1024, F_START = 2048,
       F_ARR = 4096, F_ABA = 8192, F_IZQ = 16384, F_DER = 32768, F_TRAS = 65536 /* T9.16b: el táctil trasero (en su zona) */ };
static int16_t ej(int v) { /* 0-255 (128 = centro) → −32768…32767 */
    const int x = (v - 128) * 258;
    return (int16_t)(x < -32768 ? -32768 : x > 32767 ? 32767 : x);
}
static void estado_pc(unsigned f, int lx, int ly, int rx, int ry, EstadoDisp* s) {
    memset(s, 0, sizeof *s);
    s->gamepad = 1;
    s->gp_boton[GPB_SUR] = !!(f & F_CRUZ), s->gp_boton[GPB_ESTE] = !!(f & F_CIRC), s->gp_boton[GPB_OESTE] = !!(f & F_CUAD);
    s->gp_boton[GPB_NORTE] = !!(f & F_TRI), s->gp_boton[GPB_LB] = !!(f & F_L1), s->gp_boton[GPB_RB] = !!(f & F_R1);
    s->gp_eje[GPE_LT] = (f & F_L2) ? 32767 : 0, s->gp_eje[GPE_RT] = (f & F_R2) ? 32767 : 0;
    s->gp_boton[GPB_L3] = !!(f & F_L3), s->gp_boton[GPB_R3] = !!(f & F_R3), s->gp_boton[GPB_BACK] = !!(f & F_SEL);
    s->gp_boton[GPB_START] = !!(f & F_START), s->gp_boton[GPB_PALA1] = !!(f & F_TRAS);
    s->gp_boton[GPB_CRUCETA_ARRIBA] = !!(f & F_ARR), s->gp_boton[GPB_CRUCETA_ABAJO] = !!(f & F_ABA);
    s->gp_boton[GPB_CRUCETA_IZQUIERDA] = !!(f & F_IZQ), s->gp_boton[GPB_CRUCETA_DERECHA] = !!(f & F_DER);
    s->gp_eje[GPE_IZQ_X] = ej(lx), s->gp_eje[GPE_IZQ_Y] = ej(ly), s->gp_eje[GPE_DER_X] = ej(rx), s->gp_eje[GPE_DER_Y] = ej(ry);
}
/* los mismos botones físicos → bits de sceCtrl en el modo ext2 dado */
static uint32_t ctrl(unsigned f, int ext2) {
    uint32_t b = 0;
    if (f & F_CRUZ) b |= VM_CTRL_CROSS;
    if (f & F_CIRC) b |= VM_CTRL_CIRCLE;
    if (f & F_CUAD) b |= VM_CTRL_SQUARE;
    if (f & F_TRI) b |= VM_CTRL_TRIANGLE;
    if (f & F_L1) b |= ext2 ? VM_CTRL_L1 : VM_CTRL_LTRIGGER;
    if (f & F_R1) b |= ext2 ? VM_CTRL_R1 : VM_CTRL_RTRIGGER;
    if (f & F_L2) b |= VM_CTRL_LTRIGGER; /* solo con ext2 */
    if (f & F_R2) b |= VM_CTRL_RTRIGGER;
    if (f & F_L3) b |= VM_CTRL_L3;
    if (f & F_R3) b |= VM_CTRL_R3;
    if (f & F_SEL) b |= VM_CTRL_SELECT;
    if (f & F_START) b |= VM_CTRL_START;
    if (f & F_ARR) b |= VM_CTRL_UP;
    if (f & F_ABA) b |= VM_CTRL_DOWN;
    if (f & F_IZQ) b |= VM_CTRL_LEFT;
    if (f & F_DER) b |= VM_CTRL_RIGHT;
    if (f & F_TRAS) b |= VM_CTRL_TRASERO;
    return b;
}
static int pad_igual(const GcPad* a, const GcPad* b) {
    return a->boton == b->boton && a->sx == b->sx && a->sy == b->sy && a->cx == b->cx && a->cy == b->cy && a->tl == b->tl && a->tr == b->tr &&
           a->err == b->err;
}
/* una secuencia de entradas «de juego» (botones físicos + sticks), determinista */
static uint32_t semilla = 12345;
static uint32_t azar(void) { return semilla = semilla * 1103515245u + 12345u, (semilla >> 8) & 0xFFFFFF; }

/* RKO (10/12/26 10:08) — T9.16b (B): el de serie de la Vita (decisión del usuario 09:54), escrito a mano sobre el de serie de gamepad del PC: A sur,
 * B oeste, X este, Y norte, L lb, R rb, Z pala1 (táctil trasero) en la de mano y rt (R2) en la PSTV; sin analógicos de L/R (los dos son botones) */
static void perfil_esperado(int pstv, Perfil* p) {
    static const struct { int d; uint8_t tipo, idx; } T[] = {{D_A, E_GP_BOTON, GPB_SUR}, {D_B, E_GP_BOTON, GPB_OESTE}, {D_X, E_GP_BOTON, GPB_ESTE},
                                                            {D_Y, E_GP_BOTON, GPB_NORTE}, {D_L, E_GP_BOTON, GPB_LB},   {D_R, E_GP_BOTON, GPB_RB}};
    *p = *mandos_perfil_defecto(TIPO_GAMEPAD);
    p->nasig[D_L_ANALOGICO] = p->nasig[D_R_ANALOGICO] = 0;
    for (unsigned i = 0; i < sizeof T / sizeof T[0]; i++) {
        memset(&p->asig[T[i].d][0], 0, sizeof(Entrada));
        p->asig[T[i].d][0].tipo = T[i].tipo, p->asig[T[i].d][0].idx = T[i].idx, p->asig[T[i].d][0].tecla = -1, p->nasig[T[i].d] = 1;
    }
    memset(&p->asig[D_Z][0], 0, sizeof(Entrada));
    p->asig[D_Z][0].tipo = pstv ? E_GP_GATILLO : E_GP_BOTON, p->asig[D_Z][0].idx = pstv ? GPE_RT : GPB_PALA1, p->asig[D_Z][0].tecla = -1, p->nasig[D_Z] = 1;
}

static void parte1_defecto_y_juego(int mutante) {
    /* la tabla fija (Ext2, la de mano): L2/R2/L3/R3/Select no hacen nada; el táctil trasero es Z */
    static const struct { unsigned f; uint16_t gc; } TABLA[] = {
        {F_CRUZ, GC_A}, {F_CUAD, GC_B}, {F_CIRC, GC_X}, {F_TRI, GC_Y}, {F_TRAS, GC_Z}, {F_L1, GC_L}, {F_R1, GC_R}, {F_L2, 0}, {F_R2, 0},
        {F_START, GC_START}, {F_SEL, 0},  {F_L3, 0},    {F_R3, 0},
    };
    char t[64];
    Mandos m;
    EstadoPerfil ep;
    Perfil esp_p;
    int distintos = 0, n = 0;
    CHECK(vm_ext2() == 1, "Ext2 no está encendido por defecto");
    vm_modo_pstv(0);
    vm_cargar(NULL); /* SCON4_MANDOS → un fichero que no existe */
    CHECK(vm_es_defecto() && !vm_pstv() && !strcmp(vm_perfil_nombre(), "PS Vita"), "no arranca con el de serie de la Vita de mano");
    vm_botones_txt(VM_A, 0, t, sizeof t), CHECK(!strcmp(t, "Cruz"), "A = %s", t);
    vm_botones_txt(VM_B, 0, t, sizeof t), CHECK(!strcmp(t, "Cuadrado"), "B = %s", t);
    vm_botones_txt(VM_X, 0, t, sizeof t), CHECK(!strcmp(t, "Círculo"), "X = %s", t);
    vm_botones_txt(VM_Y, 0, t, sizeof t), CHECK(!strcmp(t, "Triángulo"), "Y = %s", t);
    vm_botones_txt(VM_Z, 0, t, sizeof t), CHECK(!strcmp(t, "Táctil trasero"), "Z = %s", t);
    vm_botones_txt(VM_L, 0, t, sizeof t), CHECK(!strcmp(t, "L1"), "L = %s", t);
    vm_botones_txt(VM_R, 0, t, sizeof t), CHECK(!strcmp(t, "R1"), "R = %s", t);
    for (unsigned i = 0; i < sizeof TABLA / sizeof TABLA[0]; i++) {
        GcPad p;
        uint16_t esp = TABLA[i].gc;
        if (mutante && TABLA[i].f == F_CRUZ) esp = GC_X; /* el mutante: espera A en Círculo */
        if (mutante && TABLA[i].f == F_CIRC) esp = GC_A;
        vm_pad_reiniciar();
        vm_pad(ctrl(TABLA[i].f, 1), 128, 128, 128, 128, &p);
        CHECK(p.boton == esp && p.err == 0, "tabla %u: botones 0x%04X, esperaba 0x%04X", i, p.boton, esp);
        if (esp & GC_L) CHECK(p.tl == 255, "L digital: tl = %u", p.tl);
        if (esp & GC_R) CHECK(p.tr == 255, "R digital: tr = %u", p.tr);
    }
    /* el menú no ve el toque trasero */
    CHECK(vm_botones_menu(VM_CTRL_TRASERO | VM_CTRL_CROSS) == VM_CTRL_CROSS, "vm_botones_menu deja pasar el toque trasero");
    /* ext2 = 0 (por si alguien lo apaga): LTRIGGER = L1 → L; RTRIGGER = R1 → R */
    {
        GcPad p;
        vm_modo_ext2(0);
        vm_pad(VM_CTRL_LTRIGGER, 128, 128, 128, 128, &p), CHECK(p.boton == GC_L, "ext2=0 LTRIGGER: 0x%04X", p.boton);
        vm_pad(VM_CTRL_RTRIGGER, 128, 128, 128, 128, &p), CHECK(p.boton == GC_R, "ext2=0 RTRIGGER: 0x%04X", p.boton);
        vm_pad(0, 0, 0, 0, 0, &p), CHECK(p.sx == 0 && p.sy == 0 && p.cx == 0 && p.cy == 0, "sticks a 0 (sin modo analógico) = centro");
        vm_modo_ext2(1);
    }
    /* lo que llega al juego con el de serie = mandos_evaluar del PC con el perfil esperado escrito a mano, sobre el mismo mando: 20000 frames al azar
     * en la de mano y 20000 en la PSTV (Ext2) */
    for (int pstv = 0; pstv < 2; pstv++) {
        vm_modo_pstv(pstv);
        vm_cargar(NULL);
        CHECK(vm_es_defecto() && vm_pstv() == pstv, "pstv=%d: no es el de serie", pstv);
        perfil_esperado(pstv, &esp_p);
        vm_pad_reiniciar();
        mandos_defecto(&m);
        memset(&ep, 0, sizeof ep);
        for (int k = 0; k < 20000; k++) {
            unsigned f = azar() & 0x1FFFF;
            int lx = (int)(azar() % 256), ly = (int)(azar() % 256), rx = (int)(azar() % 256), ry = (int)(azar() % 256);
            EstadoDisp s;
            GcPad a, b;
            if (k % 3 == 0) lx = ly = rx = ry = 128;
            estado_pc(f, lx, ly, rx, ry, &s);
            mandos_evaluar(&m, &esp_p, &s, &ep, NULL, 0, &a);
            vm_pad(ctrl(f, 1), (uint8_t)lx, (uint8_t)ly, (uint8_t)rx, (uint8_t)ry, &b);
            if (!pad_igual(&a, &b)) {
                if (distintos < 5) fprintf(sal, "  distinto pstv=%d k=%d f=0x%05X: PC 0x%04X %d,%d vita 0x%04X %d,%d\n", pstv, k, f, a.boton, a.sx, a.sy, b.boton, b.sx, b.sy);
                distintos++;
            }
            n++;
        }
    }
    CHECK(distintos == 0, "con el de serie, %d de %d frames distintos del esperado", distintos, n);
    fprintf(sal, "1. de serie (mano y PSTV) = mandos_evaluar con el perfil esperado: %d frames, %d distintos\n", n, distintos);
    vm_modo_pstv(0);
    vm_cargar(NULL);
    /* 2. el mutante dentro: un mapeo cambiado da otras filas con la misma secuencia */
    {
        uint32_t s0 = semilla;
        int dif = 0, filas = 0;
        GcPad a[2000], b;
        vm_modo_ext2(1);
        vm_pad_reiniciar();
        for (int k = 0; k < 2000; k++) vm_pad(ctrl(azar() & 0x0FFF, 1), 128, 128, 128, 128, &a[k]);
        semilla = s0;
        vm_poner(VM_A, VM_B_CIRCULO); /* A ↔ X */
        vm_pad_reiniciar();
        for (int k = 0; k < 2000; k++) {
            vm_pad(ctrl(azar() & 0x0FFF, 1), 128, 128, 128, 128, &b);
            dif += !pad_igual(&a[k], &b), filas++;
        }
        CHECK(dif > 0, "un mapeo cambiado da las mismas filas");
        fprintf(sal, "2. mutante (A en Círculo): %d de %d filas distintas\n", dif, filas);
        vm_restablecer();
        CHECK(vm_es_defecto(), "restablecer no vuelve al de serie");
    }
}

static void parte3_poner(void) {
    int malos = 0;
    vm_restablecer();
    CHECK(vm_poner(VM_A, VM_B_CUADRADO) == VM_B, "Cuadrado era de B");
    CHECK(vm_botones(VM_A) == 1u << VM_B_CUADRADO && vm_botones(VM_B) == 1u << VM_B_CRUZ, "intercambio A/B");
    CHECK(vm_poner(VM_X, VM_B_L1) == VM_L, "L1 era de L");
    CHECK(vm_botones(VM_L) == 1u << VM_B_CIRCULO, "L se queda con el de X (Círculo)");
    CHECK(vm_poner(VM_A, 99) == -2 && vm_poner(-1, 0) == -2, "fuera de rango");
    for (int k = 0; k < 5000; k++) {
        uint32_t todos = 0;
        vm_poner((int)(azar() % VM_ACCIONES), (int)(azar() % VM_BOTONES));
        for (int a = 0; a < VM_ACCIONES; a++) {
            if (!vm_botones(a) || (todos & vm_botones(a))) malos++;
            todos |= vm_botones(a);
        }
    }
    CHECK(malos == 0, "%d estados con una acción sin botón o un botón en dos acciones", malos);
    fprintf(sal, "3. vm_poner: 5000 cambios al azar, %d estados malos\n", malos);
    vm_restablecer();
}

static void parte4_fichero(void) {
    char r[600], r2[640];
    const char* t;
    /* no existe */
    ruta(r, sizeof r, "no_existe.ini");
    CHECK(vm_cargar(r) == 0 && vm_es_defecto() && !vm_aviso()[0], "sin fichero: de serie sin aviso");
    CHECK(vm_guardar() == 0 && !existe(r), "nada que guardar: no crea el fichero");
    /* ida y vuelta con otras secciones y comentarios */
    ruta(r, sizeof r, "ida.ini");
    escribir(r, "# mi mandos.ini\n[general]\nsocd = ultimo   # gana la última\n\n[perfil \"Otro\"]\nnombre = 8bitdo\nA = este\n# fin\n");
    CHECK(vm_cargar(r) == 0 && vm_es_defecto(), "ida.ini sin perfil PS Vita: de serie");
    vm_poner(VM_A, VM_B_R3), vm_poner(VM_Z, VM_B_L3);
    CHECK(vm_cambiado(), "cambiado");
    CHECK(vm_guardar() == 0 && !vm_cambiado(), "guardar: %s", vm_aviso());
    vm_poner(VM_Y, VM_B_R2);
    CHECK(vm_guardar() == 0, "2.º guardado: %s", vm_aviso());
    t = leer(r);
    CHECK(strstr(t, "# mi mandos.ini") && strstr(t, "socd = ultimo   # gana la última") && strstr(t, "[perfil \"Otro\"]") && strstr(t, "A = este"),
          "no conserva el resto:\n%s", t);
    CHECK(strstr(t, "[perfil \"PS Vita\"]") && strstr(t, "A = r3") && strstr(t, "Y = rt"), "sección PS Vita:\n%s", t);
    {
        uint32_t m[VM_ACCIONES];
        for (int a = 0; a < VM_ACCIONES; a++) m[a] = vm_botones(a);
        vm_restablecer();
        CHECK(vm_cargar(r) == 0 && !vm_aviso()[0], "recargar: %s", vm_aviso());
        for (int a = 0; a < VM_ACCIONES; a++) CHECK(vm_botones(a) == m[a], "acción %s: 0x%X frente a 0x%X", vm_accion_nombre(a), vm_botones(a), m[a]);
        CHECK(!vm_es_defecto(), "recargado = de serie");
    }
    {
        Mandos m;
        CHECK(mandos_leer(&m, r, stderr) == 0 && m.nerrores == 0 && m.socd_ultimo == 1, "el PC lee el fichero sin errores");
    }
    fprintf(sal, "4a. ida y vuelta:\n%s", t);
    /* roto */
    ruta(r, sizeof r, "roto.ini");
    /* RKO (10/12/26 10:50) — T9.16b (B): el directorio de la prueba se reutiliza entre ejecuciones (build/port de check.sh): cada una deja
     * un .roto y, con 10, vm_guardar ya no puede apartar el roto (fallo de la prueba, no del port). Se quitan los .roto de pruebas anteriores. */
    for (int k = 0; k < 10; k++) {
        if (k == 0) snprintf(r2, sizeof r2, "%s.roto", r);
        else snprintf(r2, sizeof r2, "%s.roto%d", r, k);
        remove(r2);
    }
    escribir(r, "[perfil \"PS Vita\"]\nA = este\nesto no es nada\n");
    CHECK(vm_cargar(r) == 1 && vm_es_defecto() && vm_aviso()[0], "roto: de serie con aviso (%s)", vm_aviso());
    fprintf(sal, "4b. roto: aviso «%s»\n", vm_aviso());
    vm_poner(VM_B, VM_B_TRIANGULO);
    CHECK(vm_guardar() == 0, "guardar tras roto: %s", vm_aviso());
    CHECK(!vm_aviso()[0], "R4: tras un guardado bueno sigue el aviso de la carga: «%s»", vm_aviso()); /* RKO (10/12/26 10:44) — T9.16b (B) */
    snprintf(r2, sizeof r2, "%s.roto", r);
    CHECK(existe(r2) && strstr(leer(r2), "esto no es nada"), "no está el .roto");
    CHECK(vm_cargar(r) == 0 && !vm_aviso()[0] && vm_botones(VM_B) == 1u << VM_B_TRIANGULO, "el nuevo no carga bien: %s", vm_aviso());
    /* perfiles que no valen */
    {
        static const char* const MALOS[] = {
            "[perfil \"PS Vita\"]\nA = back\nB = oeste\nX = este\nY = norte\nZ = rb\nL = lb\nR = rt\nSTART = start\n",
            "[perfil \"PS Vita\"]\nB = oeste\nX = este\nY = norte\nZ = rb\nL = lb\nR = rt\nSTART = start\n",
            "[perfil \"PS Vita\"]\nA = sur\nB = oeste\nX = este\nY = norte\nZ = rb\nL = lb\nR = rt\nSTART = sur\n",
            "[perfil \"PS Vita\"]\nA = sur\nB = oeste\nX = este\nY = norte\nZ = rb\nL = lb\nR = pala2\nSTART = start\n", /* T9.16b: pala1 = táctil trasero */
            "[perfil \"PS Vita\"]\nA = sur\nB = oeste\nX = este\nY = norte\nZ = rb\nL = lb\nR = rt\nSTART = start\nc.arriba = back\n",
        };
        for (unsigned i = 0; i < sizeof MALOS / sizeof MALOS[0]; i++) {
            ruta(r, sizeof r, "malo.ini");
            escribir(r, MALOS[i]);
            CHECK(vm_cargar(r) == 1 && vm_es_defecto() && vm_aviso()[0], "perfil malo %u no se rechaza", i);
            fprintf(sal, "4c. perfil malo %u: «%s»\n", i, vm_aviso());
        }
    }
    /* un perfil bueno escrito a mano */
    ruta(r, sizeof r, "bueno.ini");
    escribir(r, "[perfil \"PS Vita\"]\nA = este\nB = sur\nX = oeste\nY = norte\nZ = r3\nL = lb\nR = rb\nSTART = start\nstick = izq\nstick.arriba = cruceta.arriba\nC = der\n");
    CHECK(vm_cargar(r) == 0 && vm_botones(VM_A) == 1u << VM_B_CIRCULO && vm_botones(VM_R) == 1u << VM_B_R1, "perfil a mano: %s", vm_aviso());
    vm_cargar(NULL);
}

static int ev(uint32_t b, uint64_t ms) { return vm_asis_avanzar(b, ms); }

static void parte5_asistente(void) {
    uint64_t t = 1000;
    uint32_t antes[VM_ACCIONES];
    /* «todo»: A..R = R3, L3, R2, L2, R1, L1, Triángulo (ext2) */
    static const uint32_t PULSA[VM_ACCIONES] = {VM_CTRL_R3, VM_CTRL_L3, VM_CTRL_RTRIGGER, VM_CTRL_LTRIGGER, VM_CTRL_R1, VM_CTRL_L1, VM_CTRL_TRIANGLE};
    vm_modo_ext2(1);
    vm_restablecer();
    vm_guardar(); /* (sin ruta de pruebas: SCON4_MANDOS no existe; nada que guardar si es el de serie) */
    vm_asis_empezar(t);
    CHECK(vm_asis_activo() && vm_asis_fase() == VMA_REPOSO && vm_asis_accion() == VM_A, "empieza en reposo con A");
    CHECK(ev(VM_CTRL_CROSS, t) == VMA_EV_NADA, "con un botón abajo no arma");
    t += 200;
    CHECK(ev(VM_CTRL_CROSS, t) == VMA_EV_NADA && vm_asis_fase() == VMA_REPOSO, "sigue en reposo con el botón abajo");
    CHECK(ev(0, t) == VMA_EV_NADA, "suelto: empieza la cuenta");
    t += 100;
    CHECK(ev(0, t) == VMA_EV_NADA && vm_asis_fase() == VMA_REPOSO, "a los 100 ms aún no");
    t += 60;
    CHECK(ev(0, t) == VMA_EV_ARMADO, "a los 160 ms, armado");
    CHECK(ev(VM_CTRL_UP, t) == VMA_EV_NADA && vm_asis_fase() == VMA_ARMADO, "la cruceta no hace nada");
    for (int a = 0; a < VM_ACCIONES; a++) {
        int e;
        if (a > 0) {
            ev(0, t), t += 200, CHECK(ev(0, t) == VMA_EV_ARMADO, "paso %d no arma", a);
        }
        if (a == 2) { /* repetido: R3 ya es de A */
            CHECK(ev(VM_CTRL_R3, t) == VMA_EV_REPETIDA && vm_asis_mensaje()[0], "R3 repetido se acepta");
            fprintf(sal, "5a. repetido: «%s»\n", vm_asis_mensaje());
            ev(0, t), t += 200, CHECK(ev(0, t) == VMA_EV_ARMADO, "tras repetido no vuelve a armar");
        }
        e = ev(PULSA[a], t);
        CHECK(e == (a == VM_ACCIONES - 1 ? VMA_EV_FIN : VMA_EV_CAPTURADA), "paso %d: evento %d", a, e);
    }
    CHECK(!vm_asis_activo() && vm_asis_tragando(), "al acabar, tragando");
    CHECK(ev(VM_CTRL_TRIANGLE, t) == VMA_EV_NADA && vm_asis_tragando(), "sigue tragando con el botón abajo");
    ev(0, t);
    CHECK(!vm_asis_tragando(), "suelto: ya no traga");
    CHECK(vm_botones(VM_A) == 1u << VM_B_R3 && vm_botones(VM_B) == 1u << VM_B_L3 && vm_botones(VM_X) == 1u << VM_B_R2 &&
              vm_botones(VM_Y) == 1u << VM_B_L2 && vm_botones(VM_Z) == 1u << VM_B_R1 && vm_botones(VM_L) == 1u << VM_B_L1 &&
              vm_botones(VM_R) == 1u << VM_B_TRIANGULO,
          "el resultado del asistente");
    CHECK(vm_cambiado(), "el asistente no marca cambiado");
    {
        GcPad p;
        vm_pad(VM_CTRL_R3, 128, 128, 128, 128, &p), CHECK(p.boton == GC_A, "R3 → A tras el asistente: 0x%04X", p.boton);
        vm_pad(VM_CTRL_CROSS, 128, 128, 128, 128, &p), CHECK(p.boton == 0, "Cruz ya no hace nada: 0x%04X", p.boton);
    }
    /* Start = cancelar a medias */
    for (int a = 0; a < VM_ACCIONES; a++) antes[a] = vm_botones(a);
    vm_asis_empezar(t), ev(0, t), t += 200, ev(0, t);
    CHECK(ev(VM_CTRL_CROSS, t) == VMA_EV_CAPTURADA, "captura Cruz para A");
    ev(0, t), t += 200, ev(0, t);
    CHECK(ev(VM_CTRL_START, t) == VMA_EV_CANCELADO && !vm_asis_activo(), "Start cancela");
    for (int a = 0; a < VM_ACCIONES; a++) CHECK(vm_botones(a) == antes[a], "cancelar cambió %s", vm_accion_nombre(a));
    ev(0, t);
    /* Select al soltar = mantener (todo el asistente con Select) */
    vm_asis_empezar(t);
    for (int a = 0; a < VM_ACCIONES; a++) {
        int e;
        ev(0, t), t += 200, ev(0, t);
        CHECK(ev(VM_CTRL_SELECT, t) == VMA_EV_NADA, "Select abajo: aún nada");
        e = ev(0, t);
        CHECK(e == (a == VM_ACCIONES - 1 ? VMA_EV_FIN : VMA_EV_MANTENIDA), "Select soltado, paso %d: evento %d", a, e);
    }
    for (int a = 0; a < VM_ACCIONES; a++) CHECK(vm_botones(a) == antes[a], "mantener cambió %s", vm_accion_nombre(a));
    /* Select y después Start (el Select+Start del menú) = cancelar, no mantener */
    vm_asis_empezar(t), ev(0, t), t += 200, ev(0, t);
    ev(VM_CTRL_SELECT, t);
    CHECK(ev(VM_CTRL_SELECT | VM_CTRL_START, t) == VMA_EV_CANCELADO, "Select+Start cancela");
    ev(0, t);
    /* «uno» con intercambio */
    vm_restablecer();
    vm_asis_uno(VM_B, t), ev(0, t), t += 200, ev(0, t);
    CHECK(ev(VM_CTRL_CROSS, t) == VMA_EV_FIN, "uno: captura");
    CHECK(vm_botones(VM_B) == 1u << VM_B_CRUZ && vm_botones(VM_A) == 1u << VM_B_CUADRADO, "uno: intercambio");
    fprintf(sal, "5b. uno: «%s»\n", vm_asis_mensaje());
    ev(0, t);
    /* Select y Start nunca en una acción */
    {
        int malos = 0;
        for (int a = 0; a < VM_ACCIONES; a++)
            for (int k = 0; k < vm_perfil()->nasig[a]; k++)
                if (vm_perfil()->asig[a][k].tipo == E_GP_BOTON && (vm_perfil()->asig[a][k].idx == GPB_BACK || vm_perfil()->asig[a][k].idx == GPB_START)) malos++;
        CHECK(malos == 0, "Select o Start en una acción");
    }
    vm_restablecer();
    fprintf(sal, "5. asistente: bien si no hay FALLO arriba\n");
}

static uint32_t lector_b;
static void lector(uint32_t* b, uint8_t* lx, uint8_t* ly, uint8_t* rx, uint8_t* ry) { *b = lector_b, *lx = 128, *ly = 0, *rx = 128, *ry = 128; }

static void parte6_vivo(void) {
    EntradaConfig c;
    EntradaFila f;
    GcPad p[4], q;
    memset(&c, 0, sizeof c);
    c.puertos_tabla = 1u << 1; /* el 2 lo dejó conectado la tabla */
    vm_vivo_registrar(lector);
    CHECK(registrado == vm_vivo(), "no se registra");
    CHECK(registrado->iniciar(&c) == 0, "iniciar");
    lector_b = VM_CTRL_CROSS | VM_CTRL_TRASERO; /* T9.16b: Z = táctil trasero */
    registrado->fila(100, NULL, &f);
    gc_de_fila(&f, p);
    vm_pad_reiniciar();
    vm_pad(lector_b, 128, 0, 128, 128, &q);
    CHECK(pad_igual(&p[0], &q) && p[0].boton == (GC_A | GC_Z) && p[0].sy > 0, "puerto 1: 0x%04X sy %d", p[0].boton, p[0].sy);
    CHECK(p[1].err == 0 && p[1].boton == 0 && p[2].err == -1 && p[3].err == -1, "puertos 2-4: %d %d %d", p[1].err, p[2].err, p[3].err);
    CHECK(vm_vivo_filas() == 1, "filas %u", vm_vivo_filas());
    fprintf(sal, "6. vivo: puerto 1 0x%04X sy %d; puertos 2-4 err %d %d %d\n", p[0].boton, p[0].sy, p[1].err, p[2].err, p[3].err);
}

/* RKO (10/12/26 10:08) — T9.16b (B): 7. el táctil trasero (la zona, con toques simulados) y la PSTV (su perfil, sin táctil) */
static void parte7_trasero_y_pstv(void) {
    /* un panel como el de la Vita (el área activa la da sceTouchGetPanelInfo; aquí una cualquiera con origen distinto de 0) */
    const int x0 = 0, y0 = 108, x1 = 1919, y1 = 889, w = x1 - x0, h = y1 - y0;
    int dentro = 0, malos = 0;
    char r[600];
    const char* t;
    CHECK(vm_trasero_en_zona(x0, y0, x0, y0, x1, y1) && vm_trasero_en_zona(x1, y0, x0, y0, x1, y1), "las esquinas de arriba no cuentan");
    CHECK(!vm_trasero_en_zona(x0 + w / 2, y0, x0, y0, x1, y1), "el centro de arriba cuenta");
    CHECK(!vm_trasero_en_zona(x0, y1, x0, y0, x1, y1) && !vm_trasero_en_zona(x1, y1, x0, y0, x1, y1), "las esquinas de abajo cuentan");
    CHECK(!vm_trasero_en_zona(x0 + w / 2, y0 + h / 2, x0, y0, x1, y1), "el centro (donde se sujeta) cuenta");
    CHECK(!vm_trasero_en_zona(x0 - 1, y0, x0, y0, x1, y1) && !vm_trasero_en_zona(x0, y0 - 1, x0, y0, x1, y1), "fuera del área cuenta");
    CHECK(!vm_trasero_en_zona(5, 5, 10, 10, 10, 20), "área vacía cuenta");
    /* la rejilla entera contra la definición (35 % del ancho a cada lado, 50 % del alto) */
    for (int y = y0; y <= y1; y += 7)
        for (int x = x0; x <= x1; x += 7) {
            const int esp = (y - y0) * 100 < h * VM_TRASERO_ALTO_PCT && ((x - x0) * 100 < w * VM_TRASERO_ANCHO_PCT || (x1 - x) * 100 < w * VM_TRASERO_ANCHO_PCT);
            const int z = vm_trasero_en_zona(x, y, x0, y0, x1, y1);
            malos += z != esp, dentro += z;
        }
    CHECK(malos == 0 && dentro > 0, "rejilla: %d puntos mal, %d dentro", malos, dentro);
    fprintf(sal, "7a. zona del táctil trasero: %d puntos de la rejilla dentro, %d mal\n", dentro, malos);
    CHECK(vm_trasero_leer() == 0, "en el PC vm_trasero_leer tiene que dar 0");
    /* el asistente lo coge como un botón */
    vm_modo_pstv(0), vm_cargar(NULL);
    {
        uint64_t ms = 50000;
        vm_asis_uno(VM_A, ms), vm_asis_avanzar(0, ms), ms += 200, vm_asis_avanzar(0, ms);
        CHECK(vm_asis_avanzar(VM_CTRL_TRASERO, ms) == VMA_EV_FIN && vm_botones(VM_A) == 1u << VM_B_TRASERO && vm_botones(VM_Z) == 1u << VM_B_CRUZ,
              "uno: A = táctil trasero (y Z se queda Cruz)");
        vm_asis_avanzar(0, ms);
        vm_restablecer();
    }
    /* la PSTV: otro perfil y sin táctil */
    vm_modo_pstv(1);
    ruta(r, sizeof r, "pstv.ini");
    escribir(r, "[perfil \"PS Vita\"]\nA = pala1\nB = oeste\nX = este\nY = norte\nZ = sur\nL = lb\nR = rb\nSTART = start\n");
    CHECK(vm_cargar(r) == 0 && vm_es_defecto() && !strcmp(vm_perfil_nombre(), "PS TV"), "PSTV: la sección de la de mano no es la suya");
    CHECK(vm_botones(VM_Z) == 1u << VM_B_R2, "PSTV: Z de serie = R2");
    CHECK(vm_poner(VM_A, VM_B_TRASERO) == -2 && vm_botones(VM_A) == 1u << VM_B_CRUZ, "PSTV: el táctil no se asigna");
    CHECK(vm_mascara_de_ctrl(VM_CTRL_TRASERO) == VM_OTRO, "PSTV: el bit del táctil no es un botón");
    vm_poner(VM_Z, VM_B_L2);
    CHECK(vm_guardar() == 0, "PSTV: guardar: %s", vm_aviso());
    t = leer(r);
    CHECK(strstr(t, "[perfil \"PS Vita\"]") && strstr(t, "A = pala1") && strstr(t, "[perfil \"PS TV\"]") && strstr(t, "Z = lt"), "PSTV: el fichero:\n%s", t);
    vm_modo_pstv(0);
    CHECK(vm_cargar(r) == 0 && vm_botones(VM_A) == 1u << VM_B_TRASERO, "la de mano lee su sección del mismo fichero (A = táctil): %s", vm_aviso());
    vm_modo_pstv(1);
    CHECK(vm_cargar(r) == 0 && vm_botones(VM_Z) == 1u << VM_B_L2, "la PSTV lee la suya: %s", vm_aviso());
    escribir(r, "[perfil \"PS TV\"]\nA = pala1\nB = oeste\nX = este\nY = norte\nZ = sur\nL = lb\nR = rb\nSTART = start\n");
    CHECK(vm_cargar(r) == 1 && vm_es_defecto() && vm_aviso()[0], "PSTV con pala1 no se rechaza");
    fprintf(sal, "7b. PSTV: «%s»\n", vm_aviso());
    vm_modo_pstv(0), vm_cargar(NULL);
}

/* RKO (10/12/26 10:44) — T9.16b (B) (R3 del revisor): un dedo apoyado en el panel trasero no bloquea el asistente */
static void parte8_dedo_apoyado(void) {
    const uint32_t T = VM_CTRL_TRASERO, X = VM_CTRL_CROSS;
    uint64_t ms = 90000;
    vm_modo_pstv(0), vm_cargar(NULL);
    /* «Asignar todo» con el dedo en el panel todo el rato: arma igual (REPOSO no mira el bit) */
    vm_asis_empezar(ms);
    ev(T, ms), ms += 200;
    CHECK(ev(T, ms) == VMA_EV_ARMADO, "REPOSO no arma con el dedo apoyado atrás");
    /* armado con el dedo ya puesto: no se coge el táctil como el botón de A; Cruz sí */
    ms += 16;
    CHECK(ev(T, ms) == VMA_EV_NADA && vm_asis_paso() == 0, "el dedo que ya estaba se ha cogido como botón");
    CHECK(ev(T | X, ms + 16) == VMA_EV_CAPTURADA && vm_asis_provisional(VM_A) == 1u << VM_B_CRUZ, "con el dedo apoyado, Cruz no se coge para A");
    /* paso B: el dedo sigue; arma; se levanta y se vuelve a tocar: ahora sí es el botón */
    ms += 32, ev(T, ms), ms += 200;
    CHECK(ev(T, ms) == VMA_EV_ARMADO, "paso B: no arma con el dedo apoyado");
    ev(0, ms + 16);
    CHECK(ev(T, ms + 32) == VMA_EV_CAPTURADA && vm_asis_provisional(VM_B) == 1u << VM_B_TRASERO, "levantar y tocar otra vez no se coge");
    vm_asis_cancelar();
    /* «uno»: el final traga hasta soltar, pero no espera al dedo apoyado */
    ms += 1000;
    vm_asis_uno(VM_X, ms), ev(T, ms), ms += 200, ev(T, ms);
    CHECK(ev(T | VM_CTRL_TRIANGLE, ms + 16) == VMA_EV_FIN && vm_asis_tragando(), "uno: Triángulo no acaba");
    ev(T, ms + 32);
    CHECK(!vm_asis_tragando(), "el dedo apoyado deja el asistente tragando");
    vm_restablecer(), vm_cargar(NULL);
}

int main(int argc, char** argv) {
    const int mutante = argc > 2 && !strcmp(argv[2], "mutante");
    char r[600];
    snprintf(dir, sizeof dir, "%s", argc > 1 ? argv[1] : "prueba_vita_mandos");
    mkdir(dir, 0755);
    ruta(r, sizeof r, mutante ? "vita_mandos_mutante.txt" : "vita_mandos.txt");
    sal = fopen(r, "w");
    if (!sal) return 2;
    ruta(r, sizeof r, "no_existe_SCON4_MANDOS.ini");
    setenv("SCON4_MANDOS", r, 1); /* nunca el del usuario */
    parte1_defecto_y_juego(mutante);
    parte3_poner();
    parte4_fichero();
    parte5_asistente();
    parte6_vivo();
    parte7_trasero_y_pstv();
    parte8_dedo_apoyado();
    fprintf(sal, "%s: %d comprobaciones, %d fallos\n", fallos ? "MAL" : "BIEN", comprobaciones, fallos);
    fclose(sal);
    printf("vita_mandos%s: %d comprobaciones, %d fallos (%s/%s)\n", mutante ? " (mutante)" : "", comprobaciones, fallos, dir,
           mutante ? "vita_mandos_mutante.txt" : "vita_mandos.txt");
    return fallos ? 1 : 0;
}
