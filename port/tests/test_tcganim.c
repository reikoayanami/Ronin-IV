/* RKO (27/09/26 14:54) — T5.35: grupos TCG de la VM portados en T5.35 (seq_cmdtcg.c) y desbloqueos (save_data.c):
 *   - 0x38/00-02: movimiento de celda (origen = posición actual, destino, frames, modo 2/4/8);
 *   - 0x39/00, 1B, 0F, 12, 1D: escala, giro normalizado a ±720, ángulo fijo, EC/F0;
 *   - 0x3A/05: animación de textura en un rango de celdas;
 *   - 0x3C/18, 0x80: var = c + x·y, var |= (m & var) << s;
 *   - get_chr_unlocked_1: campo & máscara (G4NJDA) o siempre 1 (SCON4). */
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

void set_lpCTD(_TCGCELLDATA* c);
seqw* seq_opcode_group_38(_SEQ_T* seq, SREG_T* r, seqw* pc);
seqw* seq_opcode_group_39(_SEQ_T* seq, SREG_T* r, seqw* pc);
seqw* seq_opcode_group_3A(_SEQ_T* seq, SREG_T* r, seqw* pc);
seqw* seq_opcode_group_3C(_SEQ_T* seq, SREG_T* r, seqw* pc);
u32 get_chr_unlocked_1(u32 m);
void set_chr_unlocked_1(u32 m);

static seqw* prog(const u32* w, int n) {
    gu32* p = (gu32*)gmem_host(0x80910000u);
    for (int i = 0; i < n; i++) p[i].v = w[i];
    return (seqw*)p;
}
#define F32(p, o) (((gf32*)((u8*)(p) + (o)))->v)
#define S32(p, o) (((gs32*)((u8*)(p) + (o)))->v)

int main(int argc, char** argv) {
    if (argc < 2) return 2;
    setenv("SCON4_UNIMPL", "tolerant", 1);
    if (gmem_init() != 0) return 1;
    BootState bs;
    if (boot_from_iso(argv[1], &bs) != 0) return 1;

    const u32 CD = 0x80900000u, VARS = 0x80900100u, CELLS = 0x80901000u;
    memset(gmem_host(CD), 0, 0x8000);
    _TCGCELLDATA* cd = (_TCGCELLDATA*)gmem_host(CD);
    cd->tex = VARS;
    cd->cells = CELLS;
    set_lpCTD(cd);
    TcgCell* cell = (TcgCell*)gmem_host(CELLS);
    seqw* pc;

    cell[2].x = 10.0f; cell[2].y = 20.0f;
    { u32 w[] = {0x38010000, 2, 100, 200, 30}; pc = prog(w, 5); }
    CHECK(seq_opcode_group_38(NULL, NULL, pc) == pc + 5);
    CHECK(F32(&cell[2], 0x44) == 10.0f && F32(&cell[2], 0x4C) == 100.0f && S32(&cell[2], 0x2C) == 30 && cell[2].unk1C == 4);

    { u32 w[] = {0x39000001, 3, 50, 150, 10}; pc = prog(w, 5); }
    seq_opcode_group_39(NULL, NULL, pc);
    CHECK(cell[3].unk98 == 50 && S32(&cell[3], 0x90) == 150 && S32(&cell[3], 0x80) == 10 && (cell[3].unk20 & 0x40000));
    { u32 w[] = {0x391B0000, 3, 1, 2, 3}; pc = prog(w, 5); }
    seq_opcode_group_39(NULL, NULL, pc);
    CHECK((cell[3].unk20 & 0x20000) && !(cell[3].unk20 & 0x40000));
    cell[4].unk64 = 5.0f;
    { u32 w[] = {0x390F0000, 4, (u32)-1000, 8}; pc = prog(w, 4); }
    CHECK(seq_opcode_group_39(NULL, NULL, pc) == pc + 4);
    CHECK(F32(&cell[4], 0x68) == 5.0f && F32(&cell[4], 0x6C) == -280.0f && (cell[4].unk20 & 0x1000));
    { u32 w[] = {0x39120000, 4, 90}; pc = prog(w, 3); }
    seq_opcode_group_39(NULL, NULL, pc);
    CHECK(cell[4].unk64 == 90.0f && (cell[4].unk20 & 0x8000) && !(cell[4].unk20 & 0x1000));
    { u32 w[] = {0x391D0000, 5, 7, 9}; pc = prog(w, 4); }
    seq_opcode_group_39(NULL, NULL, pc);
    CHECK(cell[5].unkEC == 7 && cell[5].unkF0 == 9);

    cell[6].unkC0 = 0x55; cell[7].unkC0 = 0x66;
    { u32 w[] = {0x3A050000, 6, 7, 1, 2, 3, 0x1234}; pc = prog(w, 7); }
    CHECK(seq_opcode_group_3A(NULL, NULL, pc) == pc + 7);
    CHECK(cell[6].unkA4 == 1 && S32(&cell[7], 0xBC) == 0x1234 && S32(&cell[7], 0xB8) == 0x66 && cell[8].unkA4 == 0);

    gs32* vars = (gs32*)gmem_host(VARS);
    { u32 w[] = {0x3C180000, 3, 4, 5, 0x7FFFFF02}; pc = prog(w, 5); }
    CHECK(seq_opcode_group_3C(NULL, NULL, pc) == pc + 5 && vars[2].v == 17);
    vars[2].v = 0x3;
    { u32 w[] = {0x3C800000, 0x7FFFFF02, 1, 4}; pc = prog(w, 4); }
    seq_opcode_group_3C(NULL, NULL, pc);
    CHECK(vars[2].v == 0x13);

    set_chr_unlocked_1(0x40);
    CHECK(get_chr_unlocked_1(0x40) == (gmem_scon4 ? 1u : 0x40u) && get_chr_unlocked_1(0x80) == (gmem_scon4 ? 1u : 0u));

    printf("test_tcganim: %s\n", fails ? "FALLO" : "OK");
    gmem_shutdown();
    return fails != 0;
}
