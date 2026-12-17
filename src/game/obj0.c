/* RKO (27/09/26 11:17) — T5.24: trozo anterior de game/obj.c (0x8006F16C-0x8006F24C, G4NJDA; decomp propio): inicializar un hueco
 * de animación de modelo (flags 0x1C0, matrices identidad, parámetros por defecto). C en el DOL. */
#include "game/model.h"

typedef struct DISC_STRUCT SlotParams {
    f32 v[16];
} SlotParams;

extern SlotParams lbl_8020A3CC;  /* parámetros por defecto */
void PSMTXIdentity(f32* m);

void fn_8006F16C(ModelSlot* slot, int x) {
    slot->flags = 0;
    slot->jobj = 0;
    slot->saved_desc = 0;
    slot->dobj = 0;
    slot->model = 0;
    slot->flags |= 0x1C0;
    PSMTXIdentity((f32*)((u8*)slot + 0x44));
    PSMTXIdentity((f32*)((u8*)slot + 0x74));
    slot->params[0] = lbl_8020A3CC.v[0];
    slot->params[1] = lbl_8020A3CC.v[1];
    slot->params[2] = lbl_8020A3CC.v[2];
    slot->params[3] = lbl_8020A3CC.v[3];
    slot->params[4] = lbl_8020A3CC.v[4];
    slot->params[5] = lbl_8020A3CC.v[5];
    slot->params[6] = lbl_8020A3CC.v[6];
    slot->params[7] = lbl_8020A3CC.v[7];
    slot->params[8] = lbl_8020A3CC.v[8];
    slot->params[9] = lbl_8020A3CC.v[9];
    slot->params[10] = lbl_8020A3CC.v[10];
    slot->params[11] = lbl_8020A3CC.v[11];
    slot->params[12] = lbl_8020A3CC.v[12];
    slot->params[13] = lbl_8020A3CC.v[13];
    slot->params[14] = lbl_8020A3CC.v[14];
    slot->params[15] = lbl_8020A3CC.v[15];
}
