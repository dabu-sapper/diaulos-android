/* PORT: declarations for the main pool (game/src/3280.c) with host-pointer types. The decomp declares these in each
 * file, mostly with s32 for addresses; those local declarations were replaced by this header. */
#ifndef MAIN_POOL_H
#define MAIN_POOL_H

#include <stddef.h>
#include <stdint.h>

typedef struct PoolBlock3280 PoolBlock3280;
typedef void (*PoolFunc3280)(u8 *, s32);
struct PoolBlock3280 {
    PoolBlock3280 *prev;
    PoolBlock3280 *next;
    PoolFunc3280 func;
    s32 arg;
};
typedef struct PoolState3280 {
    size_t freeSpace;
    PoolBlock3280 *listHeadL;
    PoolBlock3280 *listHeadR;
    struct PoolState3280 *prev;
} PoolState3280;
typedef struct Pool3280 {
    OSMesg msgs[1];
    OSMesgQueue queue;
    size_t available;
    PoolBlock3280 *start;
    PoolBlock3280 *end;
    PoolBlock3280 *listHeadL;
    PoolBlock3280 *listHeadR;
    PoolState3280 *mainState;
} Pool3280;

void main_pool_init(void *start, void *end);
void *main_pool_alloc_from_pool(u32 size, s32 side);
s32 func_800027F0(void *addr, s32 runBlockFunc);
void *main_pool_alloc_with_func(u32 size, s32 side, s32 arg, void *func);
void *main_pool_alloc(u32 size, s32 side);
s32 main_pool_try_free(void *addr);
u8 *main_pool_realloc(void *addr, u32 size);
s32 main_pool_get_available(void);
s32 main_pool_push_state(s32 arg);
s32 main_pool_pop_state(s32 arg);
u8 *main_pool_search(uintptr_t addr, s32 *arg);
u8 *main_pool_set_func(void *block, s32 arg, void *func);
s32 MainPool_GetAllocationSize(void *block);
u8 *func_80002DF0(void);
size_t Port_PoolBlockSize(void *data);
void Port_GfxForgetRenderTargets(const void *addr, size_t size);

#endif // MAIN_POOL_H
