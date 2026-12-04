#ifndef _72540_H_
#define _72540_H_

#include "global.h"

typedef struct unk_func_80071984_entry {
    /* 0x00 */ void *unk_00; // PORT: the model (a host pointer; was s32)
    /* 0x08 */ s32 unk_04;    // the N64 address of the model's layout
    /* 0x0C */ s32 unk_08;
} unk_func_80071984_entry;

typedef struct unk_func_80071984 {
    /* 0x000 */ unk_func_80071984_entry unk_000[0xE3];
    /* 0xAA4 */ s32 unk_AA4;
} unk_func_80071984;


// PORT: My Room's resource file (host-sized: lifted storage is sized from this declaration)
extern unk_func_80071984 D_82409FC0;

/* Function prototypes */
// PORT: the pool is a pointer (was s32), as are the entries' models
unk_func_80071984 *func_80071940(void *arg0, unk_func_80071984 *arg1);
void func_80071A40(unk_func_80071984 *arg0, s16 *arg1);
void *func_80071ADC(unk_func_80071984 *arg0, s32 arg1);


void func_80071984(unk_func_80071984 *arg0, s32 arg1);
s32 func_80071AA0(unk_func_80071984 *arg0, s32 arg1);

#endif // _72540_H_
