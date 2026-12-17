/* RKO (26/09/26 11:15) — game/slib_ram.c (C++): SLIB_FdbSearch(char*) → SLIB_FdbSearch__FPc */
#include "types.h"
typedef struct SlibFile { u8 pad[0x1C]; char name[1]; } SlibFile;
typedef struct FdbNode { SlibFile* file; u32 unk4; struct FdbNode* next; } FdbNode;
typedef struct Fdb { u8 pad[0x18]; FdbNode* list; } Fdb;
extern Fdb lbl_80222A50;
int SLIB_AreSameFile(char* a, char* b);

SlibFile* SLIB_FdbSearch(char* name) {
    SlibFile* file;
    FdbNode* node = lbl_80222A50.list;
    while ((file = node->file) != (SlibFile*)1) {
        if (SLIB_AreSameFile(file->name, name) == 0) {
            return file;
        }
        node = node->next;
    }
    return 0;
}
