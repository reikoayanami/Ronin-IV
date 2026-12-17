/* RKO (27/09/26 09:52) — T5.19: tarea TCGSEQ = tarea de la VM SEQ con una celda TCG (tcg_cell.c: dibujo 2D de los
 * menús). La crean las peticiones de tcgseq_req.c y la ejecuta TCGSEQ_Task (seq_cmdtcg.c) cada frame. */
#ifndef GAME_TCGSEQ_H
#define GAME_TCGSEQ_H
#include "game/seq.h"

/* una celda (elemento 2D: sprite/texto)
 * RKO (29/09/26 21:13) — T5.40: rellenos partidos en los campos que usa TCG_UpdateCellData (tcg_upd.c). Bits de unk1C:
 * movimiento de x/y (1 lineal, 2 acelera, 3 frena, 4 velocidad con vuelta, 5 acercamiento, 6 Bézier) y del punto 3D de
 * la zona extra (7-10); 0x10000 = girar con el padre. Bits de unk20: escala (1-3, 17-20), giro (4, 12-14), tipo
 * especial (5: unk14), texto (6, 7, 11), oscilación (8 posición, 9 escala, 10 giro). */
typedef struct DISC_STRUCT TcgCell {
    s32 unk0;
    s32 unk4;                  /* -1 */
    s32 unk8;
    s32 unkC;
    s32 unk10;
    s32 unk14;
    s32 unk18;                 /* -1 */
    s32 unk1C;
    s32 unk20;
    u8 unk24[4];
    s32 unk28;                 /* 0x28 frame del movimiento (bits de unk1C) */
    s32 unk2C;                 /* 0x2C frames del movimiento */
    f32 unk30;                 /* 0x30 factor del acercamiento (bit 5 de unk1C) */
    f32 x;                     /* 0x34 */
    f32 y;                     /* 0x38 */
    f32 unk3C;                 /* 0x3C x en pantalla (x + la del padre) */
    f32 unk40;                 /* 0x40 y en pantalla */
    f32 unk44;                 /* 0x44 origen x del movimiento (bit 4: borde menor) */
    f32 unk48;                 /* 0x48 origen y */
    f32 unk4C;                 /* 0x4C destino x (bit 4: borde mayor) */
    f32 unk50;                 /* 0x50 destino y */
    f32 unk54;                 /* 0x54 punto de control x (Bézier) */
    f32 unk58;                 /* 0x58 punto de control y */
    f32 unk5C;                 /* 0x5C velocidad x (bit 4) */
    f32 unk60;                 /* 0x60 velocidad y */
    f32 unk64;
    f32 unk68;                 /* 0x68 giro inicial (bits 12-14 de unk20) o por frame (bit 4) */
    f32 unk6C;                 /* 0x6C giro final */
    s32 unk70;                 /* 0x70 frame del giro */
    s32 unk74;                 /* 0x74 frames del giro */
    s32 unk78;                 /* 0x78 frame de la escala x */
    s32 unk7C;                 /* 0x7C frame de la escala y */
    s32 unk80;                 /* 0x80 frames de la escala x */
    s32 unk84;                 /* 0x84 frames de la escala y */
    s32 unk88;                 /* 0x88 escala inicial x (%) */
    s32 unk8C;                 /* 0x8C escala inicial y */
    s32 unk90;                 /* 0x90 escala final x */
    s32 unk94;                 /* 0x94 escala final y */
    s32 unk98;                 /* 100 */
    s32 unk9C;                 /* 100 */
    s32 unkA0;                 /* 0xA0 texto: desplazamiento en el script */
    s32 unkA4;
    s32 unkA8;                 /* 0xA8 frame de la animación de color (unkA4) */
    s32 unkAC;                 /* 0xAC frames de la animación de color */
    s32 unkB0;                 /* 0xB0 mezcla inicial (0-256) */
    s32 unkB4;                 /* 0xB4 mezcla final */
    u32 unkB8;                 /* 0xB8 color A (RGBA) */
    u32 unkBC;                 /* 0xBC color B */
    s32 unkC0;                 /* -1 */
    f32 unkC4;                 /* 0xC4 oscilación en curso x (bits 8-10 de unk20) */
    f32 unkC8;                 /* 0xC8 oscilación en curso y */
    f32 unkCC;                 /* 0xCC amplitud x */
    f32 unkD0;                 /* 0xD0 amplitud y */
    f32 unkD4;                 /* 0xD4 fase x (grados) */
    f32 unkD8;                 /* 0xD8 fase y */
    f32 unkDC;                 /* 0xDC paso de la fase x */
    f32 unkE0;                 /* 0xE0 paso de la fase y */
    f32 unkE4;                 /* 0xE4 factor de la amplitud x por frame */
    f32 unkE8;                 /* 0xE8 factor de la amplitud y por frame */
    s32 unkEC;                 /* 0xEC */
    s32 unkF0;                 /* 0xF0 */
} TcgCell;
GMEM_ASSERT_SIZE(TcgCell, 0xF4);

/* zona extra de cada celda (_TCGCELLDATA.extra, 0x68 B por celda): punto 3D que mueven los bits 7-10 de unk1C
 * RKO (30/09/26 08:02) — T5.42: movida aquí desde tcg_upd.c (la reciben también los tipos especiales de tcg_type.c) */
typedef struct DISC_STRUCT TcgExtra {
    u8 unk0[4];
    f32 pos[3];                /* 0x04 en curso */
    u8 unk10[0xC];
    f32 from[3];               /* 0x1C origen */
    f32 to[3];                 /* 0x28 destino */
    f32 ctrl[3];               /* 0x34 punto de control (Bézier) */
    u8 unk40[0x28];
} TcgExtra;
GMEM_ASSERT_SIZE(TcgExtra, 0x68);

typedef struct DISC_STRUCT _TCGCELLDATA {
    DISC_PTR(u32) tex;         /* 0x00 texturas del script (ids 0x7FFFFF00+n en los operandos: TCGRead) */
    u32 ntex;                  /* 0x04 */
    DISC_PTR(TcgCell) cells;   /* 0x08 */
    u32 ncell;                 /* 0x0C */
    s32 unk10;                 /* 0x10 */
    DISC_PTR(void) extra;      /* 0x14 0x68 B por celda */
} _TCGCELLDATA;
GMEM_ASSERT_SIZE(_TCGCELLDATA, 0x18);

typedef struct DISC_STRUCT _TCGSEQ_TASK {
    s32 state;                 /* 0x00 SEQ_EXIT = terminar */
    u32 arg;                   /* 0x04 */
    _SEQ_T seq;                /* 0x08 */
    _TCGCELLDATA cell;         /* 0x30 */
} _TCGSEQ_TASK;
GMEM_ASSERT_SIZE(_TCGSEQ_TASK, 0x48);

#ifndef __cplusplus
#define TCGSEQ_Task TCGSEQ_Task__FP12_TCGSEQ_TASKUi
#define TCG_FreeCellData TCG_FreeCellData__FP12_TCGCELLDATA
#endif
int TCGSEQ_Task(struct _TCGSEQ_TASK* t, unsigned int msg);
void TCG_FreeCellData(struct _TCGCELLDATA* c);
/* el nombre del mapa dice (_TCGCELLDATA*, u32, int, u32), pero TCGSEQ_Task solo le pasa &t->seq */
#define TCG_UpdateCellData TCG_UpdateCellData__FP12_TCGCELLDATAUiiUl

EXTERN_C_BEGIN
void TCG_UpdateCellData(struct _SEQ_T* seq);
void set_lpCTD(struct _TCGCELLDATA* c);    /* celda en curso */
struct _TCGCELLDATA* get_lpCTD(void);
extern GPTR(_TCGCELLDATA) lbl_80277198;   /* celda en curso */
void fn_80096A18(struct _TCGSEQ_TASK* t, void* script, ObjEntry* obj, int off);
/* seq_req.c */
struct _TCGSEQ_TASK* fn_80099350(char* path, int prio, int arg);
struct _TCGSEQ_TASK* seq_init(char* path, int prio, int arg);
struct _TCGSEQ_TASK* fn_800993C0(void* script, int off, int prio, int arg);
struct _TCGSEQ_TASK* seq_init_from_seq(void* script, int off, int prio, int arg);
/* seq_cmdtcg2.c */
seqw* seq_opcode_group_36(struct _SEQ_T* seq, struct SREG_T* r, seqw* pc);
s32 TCGRead2(s32* p);
s32 TCGRead(s32* p);
EXTERN_C_END
#endif
