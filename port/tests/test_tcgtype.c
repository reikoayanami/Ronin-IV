/* RKO (30/09/26 08:18) — T5.42: tipos especiales de celda TCG en el port (game/tcg_type.c), con el arranque desde la ISO y
 * los dibujos/manejadores sin portar como stubs tolerantes:
 *   - fn_800D8B98 (tabla de salto de los tipos 100-200): devuelve 1 en 107, 108, 114-130 y 200 y 0 en el resto
 *     (incluidos los tipos sin caso y los < 100 / > 200), sin tocar la celda;
 *   - fn_800D912C (tarea de luces y cámara de menús): msg & 1 → estado 0xF0 y devuelve 1; otro msg → 0; 0xF0 → 0xF1;
 *     el estado 1 no cambia. */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "boot.h"
#include "game/tcgseq.h"
#include "guestmem.h"

static int fails;
#define CHECK(c)                                                                         \
    do {                                                                                 \
        if (!(c)) fprintf(stderr, "FALLO %s:%d: %s\n", __FILE__, __LINE__, #c), fails++; \
    } while (0)

s32 fn_800D8B98(void* pc, void* pe);
s32 fn_800D912C(gs32* t, u32 msg);

static int want_one(int t) { return t == 107 || t == 108 || (t >= 114 && t <= 130) || t == 200; }

int main(int argc, char** argv) {
    if (argc < 2) return 2;
    setenv("SCON4_UNIMPL", "tolerant", 1);
    if (gmem_init() != 0) return 1;
    BootState bs;
    if (boot_from_iso(argv[1], &bs) != 0) return 1;

    TcgCell* c = (TcgCell*)gmem_host(0x80900000u);
    TcgExtra* e = (TcgExtra*)gmem_host(0x80901000u);
    memset(c, 0, sizeof(*c));
    memset(e, 0, sizeof(*e));
    TcgCell* pc = c;
    TcgExtra* pe = e;
    /* RKO (29/10/26 13:52) — T5.77 (P2): el tipo 114 (fn_800E08B4, ネームエントリー) ya tiene C y lee su entrada de lbl_80277310
     * (.sbss, entradas de 0x30 B): una entrada a cero (modo 0: no dibuja nada ni toca la celda) */
    memset(gmem_host(0x80903000u), 0, 0x30);
    ((gu32*)gmem_host(0x80277310u))->v = 0x80903000u;
    /* RKO (29/10/26 18:56) — T5.78 (P2): los tipos de code_800cf300.c con C (100-104, 109-113, 115, 116…) leen el bloque de
     * lbl_802772F0 (0x1F84 B de fn_800D394C: elementos desde +0x34, +0x6F4, +0xD84, +0x1444, +0x19E4 y los personajes en
     * +0x4 + 4·i): con el bloque a NULL la consola también fallaría. Un bloque a cero con el personaje 0 a cero (unkEC = 0) */
    memset(gmem_host(0x80904000u), 0, 0x2000);
    memset(gmem_host(0x80906000u), 0, 0x900);
    ((gu32*)gmem_host(0x80904004u))->v = 0x80906000u;
    ((gu32*)gmem_host(0x802772F0u))->v = 0x80904000u;
    /* y los que dibujan sprites (fn_800D9378/fn_800D9244 → init_tpl) toman su objeto 2D del búfer del frame lbl_8022B140
     * (base, cur, used, count), que en el juego prepara el bucle de dibujo: uno de 0x8000 B a cero */
    memset(gmem_host(0x80908000u), 0, 0x8000);
    ((gu32*)gmem_host(0x8022B140u))->v = 0x80908000u;
    ((gu32*)gmem_host(0x8022B144u))->v = 0x80908000u;
    ((gu32*)gmem_host(0x8022B148u))->v = 0;
    ((gu32*)gmem_host(0x8022B14Cu))->v = 0;
    /* RKO (29/10/26 19:12) — T5.78 (P1): los tipos de code_800d9434.c que dibujan cifras (120, 127, 130: fn_800DD7F8/DD6C4/DD49C/DD254) y el
     * 200 (fn_800E0AF8) leen la tabla de imágenes de su textura (0x8A, 0x90) con get_texture_by_id: un registro de texturas
     * falso (TexReg lbl_8022B168: count +0x2, data +0x4, ids +0x8) con esas dos, cada una con 16 imágenes de 16 × 16 (+0xC,
     * +0x10), en 0x80911000; se restaura tras el bucle */
    u8* treg = (u8*)gmem_host(0x8022B168u);
    u16 old_count = ((gu16*)(treg + 2))->v;
    u32 old_data = ((gu32*)(treg + 4))->v, old_ids = ((gu32*)(treg + 8))->v;
    memset(gmem_host(0x80911000u), 0, 0x300);
    ((gu16*)gmem_host(0x80911000u))->v = 0x8A;
    ((gu16*)gmem_host(0x80911002u))->v = 0x90;
    ((gu32*)gmem_host(0x80911010u))->v = 0x80911100u;
    ((gu32*)gmem_host(0x80911014u))->v = 0x80911100u;
    for (int i = 1; i <= 16; i++) ((gu32*)gmem_host(0x80911100u + 4u * (u32)i))->v = 0x80911200u;
    ((gu32*)gmem_host(0x8091120Cu))->v = 0x10;
    ((gu32*)gmem_host(0x80911210u))->v = 0x10;
    ((gu16*)(treg + 2))->v = 2;
    /* RKO (30/10/26 08:51) — T5.79 (P2): y la 0x8F, la de las cifras de los récords de stg_obj.c (fn_800D49A4… → fn_800DD254 /
     * fn_800DD7F8), con la misma tabla de imágenes */
    ((gu16*)gmem_host(0x80911004u))->v = 0x8F;
    ((gu32*)gmem_host(0x80911018u))->v = 0x80911100u;
    ((gu16*)(treg + 2))->v = 3;
    ((gu32*)(treg + 4))->v = 0x80911010u;
    ((gu32*)(treg + 8))->v = 0x80911000u;
    /* RKO (30/10/26 08:50) — T5.79 (P2): los tipos de stg_obj.c que dibujan los récords (fn_800D49A4, fn_800D4ACC, fn_800D4C54,
     * fn_800D4DDC: tablas 3, 5, 2 y 4 de lbl_80224B58 por fn_80056558) escriben el nombre del personaje de la entrada unkEC (s16 en
     * +0x20) desde la tabla de lbl_80210D84, que empieza en el id 1: con el id 0 la consola pasaría a print_text_to_screen la
     * palabra anterior a la tabla (5). La entrada 0 de esas tablas con el personaje 1; se restaura tras el bucle */
    static const u16 rk_tab[4] = {0x718, 0x588, 0x8A8, 0xA38};
    u16 old_pj[4];
    for (int k = 0; k < 4; k++) {
        gs16* pj = (gs16*)gmem_host(0x80224B58u + rk_tab[k] + 0x20u);
        old_pj[k] = (u16)pj->v;
        pj->v = 1;
    }
    static u8 before[sizeof(TcgCell)];
    int ok = 1, same = 1;
    for (int t = 90; t <= 210; t++) {
        c->unk14 = t;
        /* T5.78 (P2): el 107 (fn_800D3B60, barra) dibuja la textura de la celda (unk4 >> 24) con fn_8009F5F0, que el
         * fixture no tiene: con unk4 = -1 sale sin dibujar (como el asm) */
        c->unk4 = (t == 107) ? -1 : 0;
        /* T5.78 (P1): el 120 (fn_800DE2D0) necesita un bit de tabla en unkF0 (0x80000: los datos de stg_obj.c, sin registro);
         * el 124 (fn_800DFA70) recorre la lista de palabras de unkA0 (una palabra a 0 = vacía); el 200 (fn_800E0AF8) dibuja
         * la imagen 0 de la textura unk4 >> 24 (0x90) */
        if (t == 200) c->unk4 = (s32)0x90000000u;
        c->unkF0 = (t == 120) ? 0x80000 : 0;
        c->unkA0 = (t == 124) ? (s32)0x80903000u : 0;
        memcpy(before, c, sizeof(*c));
        s32 r = fn_800D8B98(&pc, &pe);
        if (r != want_one(t)) {
            fprintf(stderr, "  tipo %d: devuelve %d\n", t, (int)r);
            ok = 0;
        }
        if (memcmp(before, c, sizeof(*c)) != 0 || pc != c || pe != e) same = 0;
    }
    for (int k = 0; k < 4; k++) ((gs16*)gmem_host(0x80224B58u + rk_tab[k] + 0x20u))->v = (s16)old_pj[k];
    ((gu16*)(treg + 2))->v = old_count;
    ((gu32*)(treg + 4))->v = old_data;
    ((gu32*)(treg + 8))->v = old_ids;
    CHECK(ok);
    CHECK(same);

    gs32* task = (gs32*)gmem_host(0x80902000u);
    task->v = 1;
    CHECK(fn_800D912C(task, 2) == 0 && task->v == 1);
    CHECK(fn_800D912C(task, 1) == 1 && task->v == 0xF0);
    CHECK(fn_800D912C(task, 0) == 0 && task->v == 0xF1);
    task->v = 1;
    CHECK(fn_800D912C(task, 0) == 0 && task->v == 1);

    printf("test_tcgtype: %s\n", fails ? "FALLO" : "OK");
    gmem_shutdown();
    return fails != 0;
}
