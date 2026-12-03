#ifndef _78D0_H_
#define _78D0_H_

#include "global.h"

// PORT: DisplayListState is defined in 78D0.c (the buffers are host pointers)


/* Function prototypes */
void Gfx_InitDisplayListBuffers(s32 arg0, s32 arg1);
void Gfx_FreeDisplayListBuffers(void);
void Gfx_SwapDisplayListBuffer(void);
// PORT: Gfx_GetDisplayListRange is declared in port_types.h
s32 Gfx_GetDisplayListRemaining(void);



#endif // _78D0_H_
