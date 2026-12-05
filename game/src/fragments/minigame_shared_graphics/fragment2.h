#ifndef _FRAGMENT2_H_
#define _FRAGMENT2_H_

#include "global.h"

typedef struct Fragment2State {
    /* 0x000 */ s32 active[4];
    /* 0x010 */ f32 scale;
    /* 0x014 */ s16 unk_014;
    /* 0x016 */ u8 unk_016[6];
    /* 0x01C */ s32 unk_01C;
    /* 0x020 */ S1_unk_D_86002F58_004_000 models[4]; // PORT: host model objects (were 0x168-byte N64 records)
} Fragment2State;


typedef struct Fragment2Color {
    /* 0x00 */ s32 primRed;
    /* 0x04 */ s32 primGreen;
    /* 0x08 */ s32 primBlue;
    /* 0x0C */ s32 primAlpha;
    /* 0x10 */ s32 envRed;
    /* 0x14 */ s32 envGreen;
    /* 0x18 */ s32 envBlue;
} Fragment2Color;


/* Function prototypes */
void func_81900020(void *arg0);
void func_81900154(void);
void func_81900164(void *arg0, f32 arg1, f32 arg2, f32 arg3, s32 arg4);
void func_81900214(void *arg0);
void func_8190037C(s32 arg0);
void func_81900500(s32 arg0, s32 arg1);


void func_819006A0(void *arg0);

#endif // _FRAGMENT2_H_
