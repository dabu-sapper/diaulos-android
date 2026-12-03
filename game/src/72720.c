#include "global.h"
#include "72720.h"


// PORT: func_80004B4C is declared in port_types.h
// File arg1 (0..4) of the rental archive: a count byte, then 0x18-byte rental rows (fragment14 func_81307600).
u8 *func_80071B20(void *arg0, s32 arg1) { // PORT: pointers (were s32)
    if ((arg1 < 0) || (arg1 >= 5)) {
        return NULL;
    }
    return func_80004B4C(arg0, arg1);
}

u8 *func_80071B58(void *arg0, s32 arg1, s32 arg2) { // PORT: pointers (were s32)
    s32 offset;
    u8 *base;
    if (arg0 == NULL) {
        return NULL;
    }
    base = func_80004B4C(arg0, arg1);
    if (base == NULL) {
        return NULL;
    }
    offset = arg2 * 0x98;
    return base + offset + 4;
}


void func_80071E48(void *, void *);
void func_80071BB8(CopyFillDstRecord *arg0, CopyFillInput *arg1) {
    s32 i;
    if (arg1 != NULL) {
        for (i = 0; (i < (s32)arg1->count) && (i != 6); i++) {
            func_80071E48(&arg0[i], &arg1->records[i]);
        }
        for (; i < 6; i++) {
            arg0[i].bytes[0] = 0;
        }
    }
}

f32 func_80071CA0(f32 arg0, f32 *arg1) { s32 value = (s32)arg0; *arg1 = (f32)value; return arg0 - *arg1; }
