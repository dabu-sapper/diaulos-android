#ifndef _3E40_H_
#define _3E40_H_

#include "global.h"


// PORT: PoolBlock3280, PoolState3280 and Pool3280 are defined in main_pool.h (host types)


/* Function prototypes */
void Util_InitMainPools(void);
void Util_DrawRect(Gfx** dlist, s32 ulx, s32 lrx, u16 color);
void func_800034E4(Gfx **dlist);
void Util_Memclear(u64 *dest, u32 size);
s32 Util_CheckStubMemArea(u64 *ptr);

#endif // _3E40_H_
