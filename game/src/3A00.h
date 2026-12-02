#ifndef _3A00_H_
#define _3A00_H_

#include "global.h"

// PORT: MemPoolBlock3A00 and MemPool3A00 are defined in main_pool.h

typedef struct MemPoolInit3A00 {
    /* 0x00 */ OSMesg msgs[1];
    /* 0x04 */ OSMesgQueue queue;
    /* 0x1C */ u32 available;
    /* 0x20 */ MemPoolBlock3A00 *firstBlock;
    /* 0x24 */ MemPoolBlock3A00 *freeList;
    /* 0x28 */ MemPoolBlock3A00 initialBlock;
} MemPoolInit3A00;

typedef unsigned int	S1_size_t;

typedef struct S1_MemoryPool {
    /* 0x00 */ OSMesg msgs[1];
    /* 0x04 */ OSMesgQueue queue;
    /* 0x1C */ S1_size_t available;
    /* 0x20 */ struct S1_MemoryBlock *firstBlock;
    /* 0x24 */ struct S1_MemoryBlock freeList;
} S1_MemoryPool;

/* Function prototypes */
// PORT: mem_pool_try_init is declared in main_pool.h
// PORT: mem_pool_alloc is declared in main_pool.h
// PORT: mem_pool_free is declared in main_pool.h
// PORT: MainPool_ResetState is declared in main_pool.h


// PORT: MainPool_AllocState is declared in main_pool.h
// PORT: MainPool_FinalizeAllocation is declared in main_pool.h
// PORT: MainPool_AllocAligned is declared in main_pool.h

#endif // _3A00_H_
