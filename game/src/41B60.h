#ifndef _41B60_H_
#define _41B60_H_

#include "global.h"

typedef struct unk_func_8004186C {
    u32 unk_00;
    u32 unk_04;
    u32 unk_08;
    u32 unk_0C;
    u32 unk_10;
    u32 unk_14;
    u32 unk_18;
} unk_func_8004186C;

/* Function prototypes */
/* PORT: func_800429D8 is declared in port_types.h */ // PORT: host types, as in 41B60.c


void PokeIcon_InitResourceArchives(void);
// PORT: func_80041FA0 is declared in port_types.h
// PORT: func_80041FD0 is declared in port_types.h
// PORT: func_800427B8 is declared in port_types.h
// PORT: func_800428F8 is declared in port_types.h
S1_arg1_func_80019420 * BattleAnim_LoadResourceTable(s32 arg0);

#endif // _41B60_H_
