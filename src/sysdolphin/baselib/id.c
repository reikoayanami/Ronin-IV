/* RKO (27/09/26 10:50) — T5.24: sysdolphin/baselib/id.c (0x801C9898-0x801C9B24, G4NJDA; decomp propio, KAR solo de
 * referencia): tabla ID → dato con 101 cubos encadenados (entradas de 0xC B de su propia reserva). Los cargadores de
 * HSD la usan con el descriptor como ID para compartir objetos ya cargados (JObj referenciados). C en el DOL. */
#include "sysdolphin/objalloc.h"

extern HSD_ObjAllocData lbl_8024CAF8;
extern HSD_IDTable lbl_8024CB24;
extern char lbl_80276E48[5];     /* "id.c" */
extern char lbl_80276E50[6];     /* "entry" */
void __assert(char* file, int line, char* cond);
void* memset(void* p, int c, GSIZE n);

HSD_ObjAllocData* HSD_IDGetAllocData(void) {
    return &lbl_8024CAF8;
}

void HSD_IDInitAllocData(void) {
    HSD_ObjAllocInit(&lbl_8024CAF8, sizeof(HSD_IDEntry), 4);
}

void HSD_IDSetup(void) {
    memset(&lbl_8024CB24, 0, sizeof(HSD_IDTable));
}

void HSD_IDInsertToTable(HSD_IDTable* t, u32 id, void* data) {
    HSD_IDEntry* e;
    u32 h;

    if (t == NULL) {
        t = &lbl_8024CB24;
    }
    h = id % 101;
    for (e = DP(HSD_IDEntry, t->table[h]); e != NULL; e = DP(HSD_IDEntry, e->next)) {
        if (e->id == id) {
            break;
        }
    }
    if (e != NULL) {
        e->id = id;
        DP_SET(e->data, data);
        return;
    }
    e = (HSD_IDEntry*)HSD_ObjAlloc(&lbl_8024CAF8);
    if (e == NULL) {
        __assert(lbl_80276E48, 0x43, lbl_80276E50);
    }
    memset(e, 0, sizeof(HSD_IDEntry));
    e->id = id;
    DP_SET(e->data, data);
    e->next = t->table[h];
    DP_SET(t->table[h], e);
}

void HSD_IDRemoveByIDFromTable(HSD_IDTable* t, u32 id) {
    HSD_IDEntry* e;
    HSD_IDEntry* prev;
    u32 h;

    if (t == NULL) {
        t = &lbl_8024CB24;
    }
    prev = NULL;
    h = id % 101;
    for (e = DP(HSD_IDEntry, t->table[h]); e != NULL; e = DP(HSD_IDEntry, e->next)) {
        if (e->id == id) {
            if (prev != NULL) {
                prev->next = e->next;
            } else {
                t->table[h] = e->next;
            }
            HSD_ObjFree(&lbl_8024CAF8, e);
            return;
        }
        prev = e;
    }
}

void* HSD_IDGetDataFromTable(HSD_IDTable* t, u32 id, s32* success) {
    HSD_IDEntry* e;

    if (t == NULL) {
        t = &lbl_8024CB24;
    }
    for (e = DP(HSD_IDEntry, t->table[id % 101]); e != NULL; e = DP(HSD_IDEntry, e->next)) {
        if (e->id == id) {
            if (success != NULL) {
                *success = 1;
            }
            return DP(void, e->data);
        }
    }
    if (success != NULL) {
        *success = 0;
    }
    return NULL;
}
