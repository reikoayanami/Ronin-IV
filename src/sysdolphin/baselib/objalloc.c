/* RKO (27/09/26 10:50) — T5.24: sysdolphin/baselib/objalloc.c (0x801C737C-0x801C78B4, G4NJDA; decomp propio, KAR solo
 * de referencia): reservas de objetos de tamaño fijo (HSD_ObjAllocData). Cuando se acaban los libres se añade un
 * bloque (del heap propio si se fijó, si no del heap de HSD) partido en objetos encadenados. C en el DOL. */
#include "sysdolphin/objalloc.h"
#include "sysdolphin/memory.h"

extern HSD_ObjHeap lbl_8021A810;
extern char lbl_8021A820[];      /* "objalloc.c" + condiciones de los asertos */
extern char lbl_80276E10[5];     /* "data" */
extern GPTR(HSD_ObjAllocData) lbl_80277A08; /* lista de reservas */
void __assert(char* file, int line, char* cond);
void* memset(void* p, int c, GSIZE n);

void HSD_ObjSetHeap(u32 size, void* top) {
    lbl_8021A810.top = lbl_8021A810.curr = GADDR(top);
    lbl_8021A810.size = lbl_8021A810.remain = size;
}

void HSD_ObjGetHeap(u32* size, u32* top) {
    if (size != NULL) {
        *size = lbl_8021A810.size;
    }
    if (top != NULL) {
        *top = lbl_8021A810.top;
    }
}

#if defined(__MWERKS__)
/* NONMATCHING en C: solo reparto de registros (74 palabras). El DOL usa el asm original; el port, el C. */
asm u32 HSD_ObjAllocAddFree(HSD_ObjAllocData* data, u32 num) {
    nofralloc
    stwu r1, -0x20(r1)
    mflr r0
    stw r0, 0x24(r1)
    stw r31, 0x1c(r1)
    mr r31, r4
    stw r30, 0x18(r1)
    mr. r30, r3
    stw r29, 0x14(r1)
    bne lbl_801C7400
    lis r3, lbl_8021A820@ha
    li r4, 0xee
    addi r3, r3, lbl_8021A820@l
    la r5, lbl_80276E10(r13)
    bl __assert
lbl_801C7400:
    lwz r8, 0x20(r30)
    lis r3, lbl_8021A810@ha
    addi r6, r3, lbl_8021A810@l
    lwz r5, 0x0(r6)
    mullw r3, r8, r31
    cmplwi r5, 0x0
    beq lbl_801C7490
    lwz r4, 0x24(r30)
    lwz r0, 0x4(r6)
    subi r7, r4, 0x1
    lwz r4, 0x8(r6)
    add r0, r0, r7
    add r9, r5, r4
    andc r5, r0, r7
    cmplw r5, r9
    ble lbl_801C7448
    li r3, 0x0
    b lbl_801C75FC
lbl_801C7448:
    subf r4, r5, r9
    cmplw r4, r3
    bge lbl_801C7464
    divwu r0, r4, r8
    mullw r0, r0, r8
    subf r0, r0, r4
    subf r3, r0, r4
lbl_801C7464:
    divwu. r31, r3, r8
    bne lbl_801C7474
    li r3, 0x0
    b lbl_801C75FC
lbl_801C7474:
    add r4, r5, r3
    lis r3, lbl_8021A810@ha
    subf r0, r4, r9
    stw r4, 0x4(r6)
    addi r3, r3, lbl_8021A810@l
    stw r0, 0xc(r3)
    b lbl_801C74AC
lbl_801C7490:
    lwz r4, 0x24(r30)
    li r5, 0x1
    bl _HSD_MemAlloc
    mr. r5, r3
    bne lbl_801C74AC
    li r3, 0x0
    b lbl_801C75FC
lbl_801C74AC:
    subi r0, r31, 0x1
    li r6, 0x0
    cmplwi r0, 0x0
    ble lbl_801C75D8
    cmplwi r0, 0x8
    subi r3, r31, 0x9
    ble lbl_801C75A4
    addi r0, r3, 0x7
    srwi r0, r0, 3
    mtctr r0
    cmplwi r3, 0x0
    ble lbl_801C75A4
lbl_801C74DC:
    lwz r9, 0x20(r30)
    addi r10, r6, 0x1
    addi r11, r6, 0x2
    addi r12, r6, 0x3
    mullw r8, r9, r10
    addi r29, r6, 0x4
    addi r0, r6, 0x5
    addi r3, r6, 0x6
    addi r4, r6, 0x7
    addi r7, r6, 0x8
    mullw r9, r9, r6
    add r8, r5, r8
    addi r6, r6, 0x8
    stwx r8, r5, r9
    lwz r9, 0x20(r30)
    mullw r8, r9, r11
    mullw r9, r9, r10
    add r8, r5, r8
    stwx r8, r5, r9
    lwz r9, 0x20(r30)
    mullw r8, r9, r12
    mullw r9, r9, r11
    add r8, r5, r8
    stwx r8, r5, r9
    lwz r9, 0x20(r30)
    mullw r8, r9, r29
    mullw r9, r9, r12
    add r8, r5, r8
    stwx r8, r5, r9
    lwz r9, 0x20(r30)
    mullw r8, r9, r0
    mullw r9, r9, r29
    add r8, r5, r8
    stwx r8, r5, r9
    lwz r9, 0x20(r30)
    mullw r8, r9, r3
    mullw r9, r9, r0
    add r0, r5, r8
    stwx r0, r5, r9
    lwz r8, 0x20(r30)
    mullw r0, r8, r4
    mullw r3, r8, r3
    add r0, r5, r0
    stwx r0, r5, r3
    lwz r3, 0x20(r30)
    mullw r0, r3, r7
    mullw r3, r3, r4
    add r0, r5, r0
    stwx r0, r5, r3
    bdnz lbl_801C74DC
lbl_801C75A4:
    subi r3, r31, 0x1
    subf r0, r6, r3
    mtctr r0
    cmplw r6, r3
    bge lbl_801C75D8
lbl_801C75B8:
    lwz r3, 0x20(r30)
    addi r0, r6, 0x1
    mullw r0, r3, r0
    mullw r3, r3, r6
    addi r6, r6, 0x1
    add r0, r5, r0
    stwx r0, r5, r3
    bdnz lbl_801C75B8
lbl_801C75D8:
    lwz r0, 0x20(r30)
    mr r3, r31
    lwz r4, 0x4(r30)
    mullw r0, r0, r6
    stwx r4, r5, r0
    stw r5, 0x4(r30)
    lwz r0, 0xc(r30)
    add r0, r0, r31
    stw r0, 0xc(r30)
lbl_801C75FC:
    lwz r0, 0x24(r1)
    lwz r31, 0x1c(r1)
    lwz r30, 0x18(r1)
    lwz r29, 0x14(r1)
    mtlr r0
    addi r1, r1, 0x20
    blr
}
#else
u32 HSD_ObjAllocAddFree(HSD_ObjAllocData* data, u32 num) {
    u32 bytes;
    u32 i;
    u32 addr;

    if (data == NULL) {
        __assert(lbl_8021A820, 0xEE, lbl_80276E10);
    }
    bytes = data->size * num;
    if (lbl_8021A810.top != 0) {
        u32 end;
        u32 mask;

        mask = data->align - 1;
        end = lbl_8021A810.top + lbl_8021A810.size;

        addr = (lbl_8021A810.curr + mask) & ~mask;
        if (addr > end) {
            return 0;
        }
        if (end - addr < bytes) {
            bytes = (end - addr) - (end - addr) % data->size;
        }
        num = bytes / data->size;
        if (num == 0) {
            return 0;
        }
        lbl_8021A810.curr = addr + bytes;
        lbl_8021A810.remain = end - (addr + bytes);
    } else {
        addr = GADDR(_HSD_MemAlloc(bytes, data->align, 1));
        if (addr == 0) {
            return 0;
        }
    }
    for (i = 0; i < num - 1; i++) {
        DP(gu32, addr + data->size * i)->v = addr + data->size * (i + 1);
    }
    DP(gu32, addr + data->size * i)->v = GA_RAW(data->freehead);
    DP_SET(data->freehead, DP(void, addr));
    data->free += num;
    return num;
}
#endif

void* HSD_ObjAlloc(HSD_ObjAllocData* data) {
    gu32* obj;

    if (data->num_limited && data->used >= data->num_limit) {
        return NULL;
    }
    if (data->heap_limited) {
        if (data->heap_limit_num == (u32)-1) {
            if ((lbl_8021A810.top != 0 ? lbl_8021A810.remain : _HSD_MemGetRemain()) <= data->heap_limit_size) {
                data->heap_limit_num = data->used + data->free;
            }
        } else if ((lbl_8021A810.top != 0 ? lbl_8021A810.remain : _HSD_MemGetRemain()) > data->heap_limit_size) {
            data->heap_limit_num = (u32)-1;
        }
        if (data->used >= data->heap_limit_num) {
            return NULL;
        }
    }
    if (data->free == 0) {
        HSD_ObjAllocAddFree(data, 1);
        if (data->free == 0) {
            return NULL;
        }
    }
    obj = DP(gu32, data->freehead);
    DP_SET(data->freehead, DP(void, obj->v));
    data->used++;
    data->free--;
    if (data->used > data->peak) {
        data->peak = data->used;
    }
    return obj;
}

void HSD_ObjFree(HSD_ObjAllocData* data, void* obj) {
    ((gu32*)obj)->v = GA_RAW(data->freehead);
    DP_SET(data->freehead, obj);
    data->free++;
    data->used--;
}

void HSD_ObjAllocInit(HSD_ObjAllocData* data, u32 size, u32 align) {
    /* los textos van tras el heap en el .data de la TU: el original los direcciona desde &lbl_8021A810 */
    char* str = (char*)&lbl_8021A810;

    if (data == NULL) {
        __assert(str + 0x10, 0x182, lbl_80276E10);
    }
    if (data != NULL) {
        gu32* p = (gu32*)&lbl_80277A08;
        HSD_ObjAllocData* q;
        while ((q = DP(HSD_ObjAllocData, p->v)) != NULL) {
            if (q == data) {
                p->v = GA_RAW(q->next);
            } else {
                p = (gu32*)((u8*)q + 0x28);
            }
        }
    } else {
        DP_SET(GV(lbl_80277A08), NULL);
    }
    memset(data, 0, sizeof(HSD_ObjAllocData));
    data->num_limit = (u32)-1;
    data->heap_limit_size = 0;
    data->heap_limit_num = (u32)-1;
    if (align > 32) {
        __assert(str + 0x10, 0x18D, str + 0x1C);
    }
    if (HSD_GetNbBits(align) != 1) {
        __assert(str + 0x10, 0x18E, str + 0x28);
    }
    data->align = align;
    data->size = (size + (data->align - 1)) & ~(data->align - 1);
    DP_SET(data->next, GVP(HSD_ObjAllocData, lbl_80277A08));
    DP_SET(GV(lbl_80277A08), data);
}
