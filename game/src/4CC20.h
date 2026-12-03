#ifndef _4CC20_H_
#define _4CC20_H_

#include "global.h"


typedef struct TextureSelectionState {
    /* 0x00 */ s16 index;
    /* 0x02 */ s16 spacing;
    /* 0x04 */ u8* texture;
} TextureSelectionState;


/* Function prototypes */
void func_8004C020(void);
void func_8004C088(u8 *block, intptr_t arg); // PORT: host types, as in 4CC20.c
// PORT: func_8004C09C is declared in port_types.h
void func_8004C3A4(u8 *unused, intptr_t arg1); // PORT: host types, as in 4CC20.c
void func_8004C5E0(s8* output, s32 capacity, s8* input);
// PORT: func_8004C874 is declared in port_types.h
void * func_8004C8A0(void *arg0, s32 arg1, s32 arg2, s32 arg3);
s32 func_8004C8C0(u16 arg0);

#endif // _4CC20_H_
