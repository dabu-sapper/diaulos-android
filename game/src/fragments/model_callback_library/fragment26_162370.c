#include "global.h"
#include "fragment26.h"


/**
 * Loads word index + 1 of the callback's address list as a 32x32 RGBA16 texture.
 */
Gfx *DisplayList_BuildSelectedTextureSegment(Gfx *gfx, uintptr_t *textures, s32 index) { // PORT: host words (was u32 *)
    gDPLoadTextureBlock(gfx++, textures[index + 1], G_IM_FMT_RGBA, G_IM_SIZ_16b, 32, 32, 0,
        G_TX_NOMIRROR | G_TX_CLAMP, G_TX_NOMIRROR | G_TX_CLAMP,
        G_TX_NOMASK, G_TX_NOLOD, G_TX_NOLOD, G_TX_NOLOD);
    gSPEndDisplayList(gfx++);
    return gfx;
}

// PORT: D_8009491C and D_80094904 are declared in 229E0.h; Gfx_AllocDisplayList in port_types.h
/**
 * Geo callback. For model 0x58 the texture follows the animation frame (frames 0x42 to 0x49 of animations 0 and 1
 * pick textures 0 to 7); every other model cycles the 8 textures with the global frame counter.
 */
void DisplayList_InitSelectedTextureSegment(s32 arg0, DisplayListState26 *state) {
    s32 index;
    uintptr_t textures[9];
    S1_unk_D_86002F58_004_000 *model = D_8009491C; // PORT: typed (was a flat N64 view)
    if (arg0 == 2) {
        Port_PdlWords(state->addresses, textures, 9); // PORT: N64 address list in the model data
        state->gfx = Gfx_AllocDisplayList(10 * sizeof(Gfx)); // PORT: was 0x50 N64 bytes
        if (model->modelId == 0x58) {
            index = model->unk_040.unk_08 >> 16;
            if (index >= 0x42) index -= 0x42; else index = 0;
            if (index >= 8) index = 0;
            if (model->unk_040.unk_00 >= 2) index = 0;
        } else {
            index = D_80094904 & 7;
        }
        DisplayList_BuildSelectedTextureSegment(state->gfx, textures, index);
    }
}
