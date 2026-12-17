/* RKO (27/09/26 14:05) — T5.31: registro de texturas (game/texture.c, casada) y formas del personaje (chr_form.c) en el port:
 *   - fn_80085424 reserva n entradas en el heap real; load_texture da de alta / reemplaza / avisa de lleno;
 *     get_texture_by_id busca (0 = nada); set_loaded_texture_bytes cambia datos; fn_800852FC da de alta sin reemplazar;
 *     fn_800853C8 libera (el heap vuelve a su estado);
 *   - transform_chr_model: la ranura de forma (chr+0x4C + forma*0x30) pasa al personaje (+0x10C, +0x110 modelo,
 *     +0x114 movimiento, +0x16C/+0x170) y a la tarea (+0x38 → +0x1C: 0x20/0x24/0x28); forma -1 = 0; misma forma = nada. */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "boot.h"
#include "game/slib.h"
#include "guestmem.h"

static int fails;
#define CHECK(c)                                                                         \
    do {                                                                                 \
        if (!(c)) fprintf(stderr, "FALLO %s:%d: %s\n", __FILE__, __LINE__, #c), fails++; \
    } while (0)

extern u8 lbl_8022B168[];
void fn_80085424(void* t, u16 n);
void fn_800853C8(void* t);
s32 load_texture(void* data, u16 id);
void* get_texture_by_id(u16 id);
void set_loaded_texture_bytes(void* data, u16 id);
s32 fn_800852FC(void* data, u16 id);
void transform_chr_model(u8* c, s32 form);

#define W32(a, x) (((gu32*)gmem_host(a))->v = (x))
#define R32(a) (((gu32*)gmem_host(a))->v)

int main(int argc, char** argv) {
    if (argc < 2) return 2;
    setenv("SCON4_UNIMPL", "tolerant", 1);   /* transform_chr_model llama a funciones aún sin portar */
    if (gmem_init() != 0) return 1;
    BootState bs;
    if (boot_from_iso(argv[1], &bs) != 0) return 1;
    M_Init((MHeap*)lbl_80222BA8, gmem_host(0x80A00000u), 0x100000);
    int free0 = fn_80012FCC((MHeap*)lbl_80222BA8);

    void* A = gmem_host(0x80900000u);
    void* B = gmem_host(0x80900100u);
    void* C = gmem_host(0x80900200u);
    fn_80085424(lbl_8022B168, 2);
    CHECK(((gu16*)lbl_8022B168)[0].v == 2 && ((gu16*)lbl_8022B168)[1].v == 0);
    CHECK(load_texture(A, 0xA0) == 0 && get_texture_by_id(0xA0) == A);
    CHECK(load_texture(B, 0xA0) == 0 && get_texture_by_id(0xA0) == B);   /* reemplaza */
    CHECK(load_texture(A, 0x0C) == 0 && get_texture_by_id(0x0C) == A);
    CHECK(load_texture(C, 0x55) == 1);                                    /* lleno */
    CHECK(load_texture(NULL, 0x55) == -1 && load_texture(C, 0) == -1);
    CHECK(get_texture_by_id(0x55) == NULL && get_texture_by_id(0) == NULL);
    set_loaded_texture_bytes(C, 0x0C);
    CHECK(get_texture_by_id(0x0C) == C);
    CHECK(fn_800852FC(A, 0xA0) == 1);                                     /* lleno antes que repetido */
    fn_800853C8(lbl_8022B168);
    CHECK(((gu16*)lbl_8022B168)[0].v == 0 && fn_80012FCC((MHeap*)lbl_80222BA8) == free0);
    fn_80085424(lbl_8022B168, 4);
    CHECK(fn_800852FC(A, 0xA0) == 0 && fn_800852FC(B, 0xA0) == 2 && get_texture_by_id(0xA0) == A);
    fn_800853C8(lbl_8022B168);

    /* formas: personaje sintético con 2 ranuras y su tarea */
    const u32 CHR = 0x80910000u, TSK = 0x80920000u, SUB = 0x80920100u;
    memset(gmem_host(CHR), 0, 0xA08);
    memset(gmem_host(TSK), 0, 0x200);
    u8* c = (u8*)gmem_host(CHR);
    W32(CHR + 0x38, TSK);
    W32(TSK + 0x1C, SUB);
    W32(CHR + 0x24, 5);                              /* forma actual cualquiera ≠ 0 */
    W32(CHR + 0x1C, 1);                              /* personaje sin segunda forma → siempre 0 */
    W32(CHR + 0x4C + 0x0, 0x2000);                   /* ranura 0: flags de +0x854 */
    W32(CHR + 0x4C + 0x4, 0x80930000u);              /* modelo */
    W32(CHR + 0x4C + 0xC, 0x80940000u);              /* movimiento */
    W32(CHR + 0x4C + 0x20, 7);
    transform_chr_model(c, -1);
    CHECK(R32(CHR + 0x24) == 0 && R32(CHR + 0x10C) == CHR + 0x4C);
    CHECK(R32(CHR + 0x110) == 0x80930000u && R32(CHR + 0x114) == 0x80940000u);
    CHECK((R32(CHR + 0x854) & 0x2000) && R32(CHR + 0x858) == 7);
    CHECK(R32(SUB + 0x28) == CHR + 0x4C && R32(SUB + 0x24) == 0x80930000u && R32(SUB + 0x20) == 0x80940000u);
    W32(CHR + 0x110, 0x12345678u);
    transform_chr_model(c, 0);                       /* misma forma: no toca nada */
    CHECK(R32(CHR + 0x110) == 0x12345678u);
    W32(CHR + 0x1C, 0x11);                           /* con segunda forma: forma & 1 */
    W32(CHR + 0x4C + 0x30 + 0x4, 0x80950000u);
    W32(CHR + 0x110, 0);                             /* sin modelo previo: no se copia su estado */
    transform_chr_model(c, 3);
    CHECK(R32(CHR + 0x24) == 1 && R32(CHR + 0x110) == 0x80950000u && R32(CHR + 0x10C) == CHR + 0x7C);

    printf("test_texture: %s\n", fails ? "FALLO" : "OK");
    gmem_shutdown();
    return fails != 0;
}
