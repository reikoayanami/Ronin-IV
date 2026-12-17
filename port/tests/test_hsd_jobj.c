/* RKO (27/09/26 11:13) — T5.24: carga de modelos de HSD en el port (jobj2/3/4/6, dobj, mobj2/4, tobj2/4, pobj2/4,
 * objalloc, id, mtx2, list) con las tablas de clase reales del DOL y un árbol sintético en RAM de consola:
 *   raíz A (DObj: MObj translúcido con una TObj con paleta; PObj de piel → B; PObj de envolventes B 0.75 / A 0.25)
 *   └─ hijo B (bit de jerarquía 0x10000000, traslación, matriz de envolvente)
 * Comprueba el árbol y la subida de bits, la tabla de IDs, las copias de MObj/TObj, el tipo de dibujo del DObj, la
 * resolución de la piel y de las envolventes (referencias individuales) y que liberar el árbol destruye los dos JObj.
 * Los stubs de render y de RObj se toleran. */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "boot.h"
#include "coro.h"
#include "guestmem.h"
#include "sysdolphin/class.h"
#include "sysdolphin/memory.h"
#include "sysdolphin/mobj.h"
#include "sysdolphin/objalloc.h"

static int fails;
#define CHECK(c)                                                                         \
    do {                                                                                 \
        if (!(c)) fprintf(stderr, "FALLO %s:%d: %s\n", __FILE__, __LINE__, #c), fails++; \
    } while (0)

extern HSD_ClassInfo lbl_8021A098;   /* hsdJObj */
void HSD_MtxInitAllocData(void);
void HSD_ListInitAllocData(void);

static u32 bump = 0x80A00000u;
static void* t_alloc(u32 size, u32 align, int flag) {
    (void)flag;
    if (align < 4) align = 4;
    bump = (bump + align - 1) & ~(align - 1);
    void* p = gmem_host(bump);
    memset(p, 0, size);
    bump += size;
    return p;
}
static void t_free(void* p) { (void)p; }
static u32 t_remain(void) { return 0x100000; }
static void t_clear(void) {}
static int t_own(void* p) { (void)p; return 1; }

/* reserva lineal de descriptores en RAM de consola */
static u32 dpos = 0x80900000u;
static void* dalloc(u32 size) {
    void* p = gmem_host(dpos);
    memset(p, 0, size);
    dpos += (size + 7) & ~7u;
    return p;
}

static void body(void* arg);

/* RKO (02/10/26 19:00) — T5.48: el cuerpo corre en una corrutina con pila en la RAM de consola, como el juego: desde T5.48
 * HSD_MObjCompileTev ya no es un stub y HSD_TExpMakeDag guarda en memoria de consola punteros a sus tablas locales
 * (en la pila), que tienen que ser direcciones de consola */
int main(int argc, char** argv) {
    if (argc < 2) return 2;
    setenv("SCON4_UNIMPL", "tolerant", 1);
    if (gmem_init() != 0) return 1;
    BootState bs;
    if (boot_from_iso(argv[1], &bs) != 0) return 1;
    Coro host, co;
    coro_init_host(&host);
    if (coro_create(&co, body, NULL, &host) != 0) return 1;
    coro_switch_to(&host, &co);
    coro_destroy(&co);
    gmem_shutdown();
    return fails != 0;
}

static void body(void* arg) {
    (void)arg;
    HSD_MemoryCallbacks* cb = (HSD_MemoryCallbacks*)gmem_host(0x808F0000u);
    cb->alloc = GFN(t_alloc);
    cb->free = GFN(t_free);
    cb->clear = GFN(t_clear);
    cb->remain = GFN(t_remain);
    cb->check_own = GFN(t_own);
    _HSD_MemSetCallbacks(cb, sizeof(*cb));
    HSD_IDSetup();
    HSD_IDInitAllocData();
    HSD_MtxInitAllocData();
    HSD_ListInitAllocData();

    /* descriptores */
    HSD_Joint* A = (HSD_Joint*)dalloc(sizeof(HSD_Joint));
    HSD_Joint* B = (HSD_Joint*)dalloc(sizeof(HSD_Joint));
    HSD_DObjDesc* D = (HSD_DObjDesc*)dalloc(sizeof(HSD_DObjDesc));
    HSD_MObjDesc* M = (HSD_MObjDesc*)dalloc(sizeof(HSD_MObjDesc));
    HSD_Material* MAT = (HSD_Material*)dalloc(sizeof(HSD_Material));
    HSD_TObjDesc* T = (HSD_TObjDesc*)dalloc(sizeof(HSD_TObjDesc));
    u8* TL = (u8*)dalloc(0x10);
    u8* IMG = (u8*)dalloc(0x18);
    HSD_PObjDesc* P1 = (HSD_PObjDesc*)dalloc(sizeof(HSD_PObjDesc));
    HSD_PObjDesc* P2 = (HSD_PObjDesc*)dalloc(sizeof(HSD_PObjDesc));
    gu32* ENV = (gu32*)dalloc(8);
    HSD_EnvelopeDesc* ED = (HSD_EnvelopeDesc*)dalloc(3 * sizeof(HSD_EnvelopeDesc));
    typedef struct DISC_STRUCT { f32 m[12]; } BEM;
    BEM* EM = (BEM*)dalloc(sizeof(BEM));

    DP_SET(A->child, B);
    DP_SET(A->u, D);
    B->flags = 0x10000000;
    B->translate.x = 1.0f, B->translate.y = 2.0f, B->translate.z = 3.0f;
    B->scale.x = 2.0f, B->scale.y = 2.0f, B->scale.z = 2.0f;
    for (int i = 0; i < 12; i++) EM->m[i] = (f32)i;
    DP_SET(B->envelopemtx, EM);
    DP_SET(D->mobjdesc, M);
    DP_SET(D->pobjdesc, P1);
    M->rendermode = 0x60000000;
    DP_SET(M->texdesc, T);
    DP_SET(M->mat, MAT);
    MAT->ambient = 0x11223344;
    MAT->alpha = 0.5f;
    T->id = 3;
    T->src = 5;
    T->blending = 0.25f;
    T->flags = 0x11;
    DP_SET(T->imagedesc, IMG);
    for (int i = 0; i < 0x10; i++) TL[i] = (u8)(0xA0 + i);
    DP_SET(T->tlutdesc, TL);
    P1->flags = POBJ_SKIN;
    DP_SET(P1->u, B);
    DP_SET(P1->next, P2);
    P2->flags = POBJ_ENVELOPE;
    DP_SET(P2->u, ENV);
    DP_SET(ENV[0].v, ED);
    DP_SET(ED[0].joint, B);
    ED[0].weight = 0.75f;
    DP_SET(ED[1].joint, A);
    ED[1].weight = 0.25f;

    /* carga */
    HSD_JObj* ja = HSD_JObjLoadJoint(A);
    CHECK(ja != NULL);
    if (ja == NULL) return; /* fails ya vale 1 */
    HSD_JObj* jb = DP(HSD_JObj, ja->child);
    CHECK(jb != NULL && DP(HSD_JObj, jb->parent) == ja && jb->next == 0);
    CHECK((ja->flags & 0x10000000) && (ja->flags & 0x40));                  /* bit subido; init pone 0x40 */
    CHECK(jb->translate.x == 1.0f && jb->translate.z == 3.0f && jb->scale.y == 2.0f);   /* la carga copia la escala del descriptor */
    CHECK(jb->envelopemtx != 0 && ((BEM*)DP(void, jb->envelopemtx))->m[11] == 11.0f);
    CHECK(HSD_IDGetDataFromTable(NULL, GADDR(B), NULL) == jb && HSD_IDGetDataFromTable(NULL, GADDR(A), NULL) == ja);
    CHECK(lbl_8021A098.nb_exist == 2);

    HSD_DObj* dobj = DP(HSD_DObj, ja->u);
    CHECK(dobj != NULL && (dobj->flags & 0xE) == 4);                        /* translúcido */
    HSD_MObj* mobj = DP(HSD_MObj, dobj->mobj);
    CHECK(mobj != NULL && mobj->rendermode == 0x60001000);
    CHECK(DP(HSD_Material, mobj->mat)->ambient == 0x11223344 && DP(HSD_Material, mobj->mat)->alpha == 0.5f);
    HSD_TObj* tobj = DP(HSD_TObj, mobj->tobj);
    CHECK(tobj != NULL && tobj->id == 3 && tobj->src == 5 && tobj->blending == 0.25f && tobj->tlut_no == 0xFF);
    CHECK(tobj->flags == 0x80000011 && DP(u8, tobj->imagedesc) == IMG && tobj->scale.x == 0.0f);
    CHECK(tobj->tlut != 0 && DP(u8, tobj->tlut) != TL && DP(u8, tobj->tlut)[15] == 0xAF);

    HSD_PObj* p1 = DP(HSD_PObj, dobj->pobj);
    HSD_PObj* p2 = p1 ? DP(HSD_PObj, p1->next) : NULL;
    CHECK(p1 != NULL && p2 != NULL && p2->next == 0);
    CHECK(DP(HSD_JObj, p1->u) == jb);                                       /* piel resuelta por ID */
    HSD_SList* sl = DP(HSD_SList, p2->u);
    CHECK(sl != NULL && sl->next == 0);
    HSD_Envelope* e0 = sl ? DP(HSD_Envelope, sl->data) : NULL;
    HSD_Envelope* e1 = e0 ? DP(HSD_Envelope, e0->next) : NULL;
    CHECK(e0 && e1 && e1->next == 0);
    CHECK(e0 && DP(HSD_JObj, e0->jobj) == jb && e0->weight == 0.75f);
    CHECK(e1 && DP(HSD_JObj, e1->jobj) == ja && e1->weight == 0.25f);
    CHECK(jb->object.ref_count_individual == 2 && ja->object.ref_count_individual == 1);

    /* liberar: la raíz sube su referencia individual mientras suelta hijos y DObj (la envolvente la suelta), y al
     * final se destruyen los dos JObj y salen de la tabla de IDs */
    HSD_JObjRemoveAll(ja);
    CHECK(HSD_IDGetDataFromTable(NULL, GADDR(B), NULL) == NULL && HSD_IDGetDataFromTable(NULL, GADDR(A), NULL) == NULL);
    CHECK(lbl_8021A098.nb_exist == 0);
    printf("test_hsd_jobj: %s (JObj vivos tras liberar: %u)\n", fails ? "FALLO" : "OK", lbl_8021A098.nb_exist);
}
