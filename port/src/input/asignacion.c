/* RKO (12/11/26 18:37) — T7.21b (B): la máquina de estados de «asignar los botones» (asignacion.h), sacada de cmd_asignar (asistente.c,
 * T7.3) sin cambiar lo que hace: los mismos pasos, la misma espera de reposo (30 %, 150 ms), la misma captura (50 %), el mismo
 * perfil y la misma escritura y comprobación de mandos.ini. La usan `scon4-mando asignar` y el asistente en pantalla. */
#include "asignacion.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include <SDL3/SDL.h>

const int asig_destino[ASIG_PASOS] = {D_A, D_B, D_X, D_Y, D_Z, D_L, D_R, D_START, D_STICK_ARRIBA, D_STICK_ABAJO,
                                      D_STICK_IZQUIERDA, D_STICK_DERECHA, D_C_ARRIBA, D_C_ABAJO, D_C_IZQUIERDA, D_C_DERECHA};

/* ------------------------------------------------------------------ los pasos ---- */
static void armar_reposo(Asignacion* a) {
    a->fase = a->paso < ASIG_PASOS ? ASIG_REPOSO : ASIG_FIN;
    a->hay_quieto = 0;
    a->t_quieto = a->t_armado = a->t_fin = 0;
}

void asig_empezar(Asignacion* a, int usa_gp, uint64_t paso_ms, uint64_t ahora_ms) {
    (void)ahora_ms;
    memset(a, 0, sizeof(*a));
    a->usa_gp = usa_gp;
    a->paso_ms = paso_ms;
    a->ultimo = -1;
    armar_reposo(a);
}

static void siguiente(Asignacion* a) {
    a->ultimo = a->paso;
    if (a->solo) a->paso = ASIG_PASOS, a->solo = 0;
    else a->paso++;
    armar_reposo(a);
}

int asig_capturar(const EstadoDisp* s, int gp, Entrada* e) {
    memset(e, 0, sizeof(*e));
    e->tecla = -1;
    if (gp && s->gamepad) {
        for (int b = 0; b < GPB_NUM; b++)
            if (s->gp_boton[b] && b != GPB_GUIDE) return e->tipo = E_GP_BOTON, e->idx = (uint8_t)b, 1;
        for (int a = GPE_IZQ_X; a <= GPE_DER_Y; a++)
            if (s->gp_eje[a] > 16384 || s->gp_eje[a] < -16384)
                return e->tipo = E_GP_EJE, e->idx = (uint8_t)a, e->signo = s->gp_eje[a] > 0 ? 1 : -1, 1;
        for (int a = GPE_LT; a <= GPE_RT; a++)
            if (s->gp_eje[a] > 16384) return e->tipo = E_GP_GATILLO, e->idx = (uint8_t)a, 1;
        return 0;
    }
    for (int b = 0; b < s->nbotones; b++)
        if (s->js_boton[b]) return e->tipo = E_JS_BOTON, e->idx = (uint8_t)b, 1;
    for (int h = 0; h < s->nhats; h++) {
        int v = s->js_hat[h];
        if (v == 1 || v == 2 || v == 4 || v == 8) return e->tipo = E_JS_HAT, e->idx = (uint8_t)h, e->idx2 = (uint8_t)v, 1;
    }
    for (int a = 0; a < s->nejes; a++) {
        int r = s->js_reposo[a], d = s->js_eje[a] - r;
        if (d > (32767 - r) / 2 && 32767 - r > 0) return e->tipo = E_JS_EJE, e->idx = (uint8_t)a, e->signo = 1, 1;
        if (-d > (r + 32768) / 2 && r + 32768 > 0) return e->tipo = E_JS_EJE, e->idx = (uint8_t)a, e->signo = -1, 1;
    }
    return 0;
}

int asig_iguales(const Entrada* a, const Entrada* b) {
    return a->tipo == b->tipo && a->idx == b->idx && a->idx2 == b->idx2 && a->signo == b->signo;
}

int asig_avanzar(Asignacion* a, const EstadoDisp* s, uint64_t ahora_ms) {
    if (a->fase == ASIG_REPOSO) { /* esperar a que todo esté en reposo (150 ms seguidos) y armar */
        if (mandos_algo_activo(s, 0.3)) a->hay_quieto = 0;
        else if (!a->hay_quieto) a->hay_quieto = 1, a->t_quieto = ahora_ms;
        else if (ahora_ms - a->t_quieto >= ASIG_QUIETO_MS) {
            a->fase = ASIG_ARMADO;
            a->t_armado = ahora_ms;
            a->t_fin = ahora_ms + a->paso_ms;
            return ASIG_EV_ARMADO;
        }
        return ASIG_EV_NADA;
    }
    if (a->fase == ASIG_ARMADO) {
        if (ahora_ms >= a->t_fin) { /* tiempo agotado: sin asignar */
            a->tiene[a->paso] = 0;
            siguiente(a);
            return ASIG_EV_SALTADO;
        }
        if (asig_capturar(s, a->usa_gp, &a->cap[a->paso])) {
            a->tiene[a->paso] = 1;
            siguiente(a);
            return ASIG_EV_CAPTURADA;
        }
    }
    return ASIG_EV_NADA;
}

void asig_saltar(Asignacion* a, uint64_t ahora_ms) {
    (void)ahora_ms;
    if (a->fase == ASIG_FIN) return;
    a->tiene[a->paso] = 0;
    siguiente(a);
}

int asig_deshacer(Asignacion* a, uint64_t ahora_ms) {
    (void)ahora_ms;
    if (a->paso == 0) return 0;
    if (a->solo) a->solo = 0; /* deshacer durante una repetición: el paso anterior al repetido, en orden */
    a->paso--;
    a->tiene[a->paso] = 0;
    a->ultimo = a->paso > 0 ? a->paso - 1 : -1;
    armar_reposo(a);
    return 1;
}

void asig_repetir(Asignacion* a, int k, uint64_t ahora_ms) {
    (void)ahora_ms;
    if (k < 0 || k >= ASIG_PASOS) return;
    a->paso = k;
    a->tiene[k] = 0;
    a->solo = 1;
    armar_reposo(a);
}

uint64_t asig_restante_ms(const Asignacion* a, uint64_t ahora_ms) {
    if (a->fase != ASIG_ARMADO || ahora_ms >= a->t_fin) return 0;
    return a->t_fin - ahora_ms;
}

int asig_repetida(const Asignacion* a, int k) {
    if (k < 0 || k >= ASIG_PASOS || !a->tiene[k]) return -1;
    for (int j = 0; j < ASIG_PASOS; j++)
        if (j != k && a->tiene[j] && asig_iguales(&a->cap[j], &a->cap[k])) return j;
    return -1;
}

/* ------------------------------------------------------------------ el perfil ---- */
void asig_perfil(const Asignacion* a, const char* nombre, const Identidad* id, const Perfil* base, Perfil* out) {
    Perfil* p = out;
    mandos_perfil_vacio(p, nombre, a->usa_gp ? TIPO_GAMEPAD : TIPO_JOYSTICK);
    if (id->vid || id->pid) p->filtro.tiene_vidpid = 1, p->filtro.vid = id->vid, p->filtro.pid = id->pid;
    else snprintf(p->filtro.nombre, sizeof p->filtro.nombre, "%.63s", id->nombre);
    if (base) { /* T7.21b: lo que el usuario ya había afinado en ese perfil se conserva */
        if (mandos_filtro_casa(&base->filtro, id)) p->filtro = base->filtro;
        p->jugador = base->jugador;
        p->zona_muerta = base->zona_muerta, p->saturacion = base->saturacion;
        p->c_zona_muerta = base->c_zona_muerta, p->c_saturacion = base->c_saturacion;
        p->gatillo_click = base->gatillo_click, p->umbral = base->umbral;
        p->socd = base->socd, p->octogono = base->octogono;
    }
    for (int k = 0; k < ASIG_PASOS; k++)
        if (a->tiene[k]) p->asig[asig_destino[k]][p->nasig[asig_destino[k]]++] = a->cap[k];
    /* sticks de gamepad: las cuatro direcciones de un mismo stick → el stick entero (analógico), y la cruceta también
     * mueve el stick (como el GCPadNew.ini del usuario); gatillos lt/rt → también el analógico */
    for (int s = 0; s < 2 && a->usa_gp; s++) {
        int bs = s ? D_C_ARRIBA : D_STICK_ARRIBA, eje = -1, todos = 1;
        for (int k = 0; k < 4; k++) {
            const Entrada* e = p->nasig[bs + k] ? &p->asig[bs + k][0] : NULL;
            int st = e && e->tipo == E_GP_EJE ? (e->idx >= GPE_DER_X) : -1;
            if (!e || st < 0 || (eje >= 0 && st != eje)) todos = 0;
            else eje = st;
        }
        if (!todos) continue;
        for (int k = 0; k < 4; k++) p->nasig[bs + k] = 0;
        mandos_entrada_de_txt(eje ? "der" : "izq", &p->asig[s ? D_C : D_STICK][0]);
        p->nasig[s ? D_C : D_STICK] = 1;
        if (!s) {
            static const char* cru[4] = {"cruceta.arriba", "cruceta.abajo", "cruceta.izquierda", "cruceta.derecha"};
            for (int k = 0; k < 4; k++) mandos_entrada_de_txt(cru[k], &p->asig[D_STICK_ARRIBA + k][0]), p->nasig[D_STICK_ARRIBA + k] = 1;
        }
    }
    for (int lr = 0; lr < 2; lr++) {
        int dst = lr ? D_R : D_L;
        for (int k = 0; k < p->nasig[dst]; k++)
            if (p->asig[dst][k].tipo == E_GP_GATILLO) {
                int da = lr ? D_R_ANALOGICO : D_L_ANALOGICO;
                p->asig[da][0] = p->asig[dst][k];
                p->nasig[da] = 1;
            }
    }
}

/* ------------------------------------------------------------------ el fichero ---- */
int asig_guardar(const char* ruta, const char* nombre, const char* cuerpo, int jugador, const Identidad* id) {
    char dir[1024], cab[96];
    snprintf(cab, sizeof cab, "[perfil \"%s\"]", nombre);
    snprintf(dir, sizeof dir, "%s", ruta);
    if (strrchr(dir, '/')) *strrchr(dir, '/') = 0, SDL_CreateDirectory(dir); /* ~/.config/scon4 la primera vez */
    if (mandos_reescribir_seccion(ruta, cab, cuerpo) != 0) return 1;
    if (jugador >= 1 && jugador <= 4) {
        char cj[32], cu[64];
        snprintf(cj, sizeof cj, "[jugador.%d]", jugador);
        snprintf(cu, sizeof cu, "dispositivo = %04x:%04x\n", id->vid, id->pid);
        if (mandos_reescribir_seccion(ruta, cj, cu) != 0) return 2;
    }
    return 0;
}

int asig_comprobar(const char* ruta, const char* nombre, const char* cuerpo, const Identidad* id, int jugador, int* otro) {
    Mandos* m2 = (Mandos*)malloc(sizeof(Mandos)); /* ~100 KiB: fuera de la pila (en el port, la del host) */
    const Perfil* q = NULL;
    char cuerpo2[4096];
    int rc = 0;
    if (otro) *otro = 0;
    if (!m2) return 3;
    if (mandos_leer(m2, ruta, stderr) != 0 || m2->nerrores) rc = 3;
    for (int i = 0; !rc && i < m2->nperfiles; i++)
        if (!strcmp(m2->perfiles[i].nombre, nombre)) q = &m2->perfiles[i];
    if (!rc && !q) rc = 4;
    if (!rc) {
        mandos_perfil_txt(q, cuerpo2, sizeof cuerpo2);
        if (strcmp(cuerpo, cuerpo2) != 0) rc = 5;
        else if (otro && mandos_perfil_de(m2, id, jugador) != q) *otro = 1;
    }
    free(m2);
    return rc;
}

/* ------------------------------------------------------------------ pruebas: el mando virtual ---- */
static const char* const canon[ASIG_PASOS] = {"sur", "oeste", "este", "norte", "rb", "lt", "rt", "start",
                                              "izq.arriba", "izq.abajo", "izq.izquierda", "izq.derecha",
                                              "der.arriba", "der.abajo", "der.izquierda", "der.derecha"};
static char pulsa[ASIG_PASOS][24];
static int pulsa_leido, pulsa_propio;

const char* asig_virtual_entrada(int paso) {
    if (paso < 0 || paso >= ASIG_PASOS) return NULL;
    if (!pulsa_leido) {
        const char* s = getenv("SCON4_ASIGNAR_PULSA");
        pulsa_leido = 1;
        if (s && *s) {
            int k = 0;
            while (*s && k < ASIG_PASOS) {
                size_t n = strcspn(s, ",");
                snprintf(pulsa[k++], sizeof pulsa[0], "%.*s", (int)(n < sizeof pulsa[0] ? n : sizeof pulsa[0] - 1), s);
                s += n + (s[n] == ',');
            }
            if (k == ASIG_PASOS) pulsa_propio = 1;
            else fprintf(stderr, "scon4: SCON4_ASIGNAR_PULSA: hacen falta %d entradas separadas por comas (hay %d): las de serie\n",
                         ASIG_PASOS, k);
        }
    }
    if (!pulsa_propio) return canon[paso];
    return strcmp(pulsa[paso], "-") ? pulsa[paso] : NULL;
}

void asig_virtual_actuar(struct SDL_Joystick* js, int paso, int pulsar) {
    Entrada e;
    const char* t;
    if (!js) return;
    for (int b = 0; b <= SDL_GAMEPAD_BUTTON_DPAD_RIGHT; b++) SDL_SetJoystickVirtualButton(js, b, false);
    for (int a = 0; a < SDL_GAMEPAD_AXIS_COUNT; a++)
        SDL_SetJoystickVirtualAxis(js, a, a >= SDL_GAMEPAD_AXIS_LEFT_TRIGGER ? -32768 : 0);
    if (!pulsar || !(t = asig_virtual_entrada(paso)) || mandos_entrada_de_txt(t, &e) != 0) return;
    if (e.tipo == E_GP_BOTON) SDL_SetJoystickVirtualButton(js, e.idx, true);
    else if (e.tipo == E_GP_EJE) SDL_SetJoystickVirtualAxis(js, e.idx, e.signo > 0 ? 32767 : -32768);
    else if (e.tipo == E_GP_GATILLO) SDL_SetJoystickVirtualAxis(js, e.idx, 32767);
}
