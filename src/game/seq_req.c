/* RKO (26/09/26 22:05) — T5.16: game/seq_req.c, TU PARCIAL (0x80099350-0x80099430, G4NJDA; nombre propio; empieza
 * justo donde acaba game/tcg_cell.c). Pedir al cargador TCGSEQ que cargue y ejecute un script SEQ (al final o al
 * principio de la cola, o desde otro script) y dejar a cero los 5 parámetros de la petición (+0x30…+0x40).
 * RKO (27/09/26 10:40) — T5.19: devuelven la tarea (el grupo 0x36 la guarda en r19/r21 del hilo) y las variantes
 * «desde script» reciben (script, desplazamiento, prioridad, arg). C++ en el DOL. */
#include "game/game.h"
#include "game/tcgseq.h"

EXTERN_C_BEGIN
_TCGSEQ_TASK* TCGSEQ_ReqLoadNext(char* path, int prio, int arg);
_TCGSEQ_TASK* TCGSEQ_ReqLoadPrev(char* path, int prio, int arg);
_TCGSEQ_TASK* fn_800968F8(void* script, int off, int prio, int arg);
_TCGSEQ_TASK* fn_80096988(void* script, int off, int prio, int arg);

/* T5.19: los 5 primeros campos de la celda TCG (texturas, celdas y unk10; no la zona extra) */
#define SEQ_REQ_CLEAR(t)          \
    do {                          \
        (t)->cell.tex = 0;        \
        (t)->cell.ntex = 0;       \
        (t)->cell.cells = 0;      \
        (t)->cell.ncell = 0;      \
        (t)->cell.unk10 = 0;      \
    } while (0)

_TCGSEQ_TASK* fn_80099350(char* path, int prio, int arg) {
    _TCGSEQ_TASK* t = TCGSEQ_ReqLoadNext(path, prio, arg);
    SEQ_REQ_CLEAR(t);
    return t;
}

_TCGSEQ_TASK* seq_init(char* path, int prio, int arg) {
    _TCGSEQ_TASK* t = TCGSEQ_ReqLoadPrev(path, prio, arg);
    SEQ_REQ_CLEAR(t);
    return t;
}

_TCGSEQ_TASK* fn_800993C0(void* script, int off, int prio, int arg) {
    _TCGSEQ_TASK* t = fn_800968F8(script, off, prio, arg);
    SEQ_REQ_CLEAR(t);
    return t;
}

_TCGSEQ_TASK* seq_init_from_seq(void* script, int off, int prio, int arg) {
    _TCGSEQ_TASK* t = fn_80096988(script, off, prio, arg);
    SEQ_REQ_CLEAR(t);
    return t;
}
EXTERN_C_END
