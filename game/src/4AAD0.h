#ifndef _4AAD0_H_
#define _4AAD0_H_

#include "global.h"

typedef struct unk_D_801270AC {
    /* 0x00 */ u8 pad_00[6];
    /* 0x06 */ u16 unk_06;
    /* 0x08 */ u16 unk_08;
} unk_D_801270AC;


/* Function prototypes */
void func_80049ED0(void);
s32 Input_GetRepeatedDPad(void);
void Input_SetRepeatController(void *value); // PORT: a pointer (was s32)

#endif // _4AAD0_H_
