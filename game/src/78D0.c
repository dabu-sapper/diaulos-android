#include "global.h"
#include "78D0.h"
#include "3280.h"
#include "interp_hooks.h"


extern Gfx *D_800D0510;

// PORT: the two display list buffers. On the N64 they are words at D_800D0518 (buffer 0, buffer 1, the end of the
// current one, the size) and a u16 index at D_800D0528; the buffers are host pointers here, so this is a struct.
typedef struct DisplayListState {
    Gfx *entries[2];
    u8 *end; // allocations from the top of the current buffer (Gfx_AllocDisplayList) move it down
    s32 size;
    s16 index;
} DisplayListState;
static DisplayListState sDisplayLists;

// PORT: main_pool_alloc_with_func is declared in main_pool.h
void Gfx_InitDisplayListBuffers(s32 arg0, s32 arg1) {
    // PORT: arg0 is the N64 size (8-byte commands); a host command is sizeof(Gfx), so the buffers scale with it (as in
    // Stadion's gfx_buffer.c). Without this the title screen's list ran past its buffer into the stage context.
    arg0 = arg0 / 8 * (s32)sizeof(Gfx);
    sDisplayLists.index = 0;
    sDisplayLists.size = arg0;
    sDisplayLists.entries[0] = main_pool_alloc_with_func(arg0, arg1, 0x44594E30, 0);
    sDisplayLists.entries[1] = main_pool_alloc_with_func(arg0, arg1, 0x44594E31, 0);
    Gfx_SwapDisplayListBuffer();
}

// PORT: main_pool_try_free is declared in main_pool.h
void Gfx_FreeDisplayListBuffers(void) {
    main_pool_try_free(sDisplayLists.entries[1]);
    main_pool_try_free(sDisplayLists.entries[0]);
}

void Gfx_SwapDisplayListBuffer(void) {
    DisplayListState *state = &sDisplayLists;
    Gfx *entry;

    state->index = state->index ^ 1;
    entry = state->entries[state->index];
    state->end = (u8 *)entry + state->size;
    D_800D0510 = entry;
    Port_InterpBeginFrame(entry); // PORT: Smooth motion records this frame's matrices (interp.cpp)
}

void Gfx_GetDisplayListRange(void **arg0, s32 *arg1) {
    DisplayListState *state = &sDisplayLists;

    *arg1 = (s32)((u8 *)D_800D0510 - (u8 *)state->entries[state->index]);
    *arg0 = state->entries[state->index];
}

Gfx *Gfx_AllocDisplayList(s32 arg0) {
    u8 *value;
    Gfx *result = NULL;

    arg0 = (arg0 + 7) & ~7;
    value = sDisplayLists.end - arg0;
    if (value >= (u8 *)D_800D0510) {
        sDisplayLists.end = value;
        result = (Gfx *)value;
    }
    return result;
}

s32 Gfx_GetDisplayListRemaining(void) {
    return (s32)(sDisplayLists.end - (u8 *)D_800D0510);
}
