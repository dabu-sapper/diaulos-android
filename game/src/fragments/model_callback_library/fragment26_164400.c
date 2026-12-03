#include "global.h"
#include "fragment26.h"


// PORT: D_8009491C and D_80094904 are declared in 229E0.h
// Configures two wrapping RGBA16 tiles with offsets derived from the frame counter.
// The source shape follows Stadium 1's func_81002530 (particle_data_library_2577F0.c).
// Tile 1 retains the retail horizontal start/end coordinates, which are equal.
void DisplayList_BuildScrollingDualTexture(Gfx *gfx, uintptr_t *textures) { // PORT: host words (was u32 *)
    s32 phase;
    s16 u;
    s16 v;
    s16 second_v;
    if (((S1_unk_D_86002F58_004_000 *)D_8009491C)->textureMode == 0) { // PORT: typed (was byte 0x1C)
        phase = (s16)(-D_80094904 * 16);
        u = phase >> 4;
        v = 0x4000 - (phase >> 4);
        second_v = 0x4000 - ((phase >> 3) & 0xFFFF);
        gSPDisplayList(gfx++, D_810061B0);
        gDPLoadTextureTile(gfx++, textures[0], G_IM_FMT_RGBA, G_IM_SIZ_16b, 32, 32, 0, 0, 31, 31, 0,
            G_TX_WRAP, G_TX_WRAP, 5, 5, G_TX_NOLOD, G_TX_NOLOD);
        gDPSetTileSize(gfx++, 0, u, v, u + 31, v + 31);
        gDPLoadMultiTile(gfx++, textures[1], 256, 1, G_IM_FMT_RGBA, G_IM_SIZ_16b, 32, 32, 0, 0, 31, 31, 0,
            G_TX_WRAP, G_TX_WRAP, 5, 5, G_TX_NOLOD, G_TX_NOLOD);
        gDPSetTileSize(gfx++, 1, v, second_v, v, second_v + 31);
    }
    gSPEndDisplayList(gfx++);
}

// PORT: Gfx_AllocDisplayList is declared in port_types.h

void DisplayList_InitScrollingDualTexture(s32 phase, DisplayListState26 *state) {
    Gfx *gfx;
    uintptr_t addresses[2];
    if (phase == 2) {
        Port_PdlWords(state->addresses, addresses, 2); // PORT: N64 address list in the model data
        gfx = (Gfx *)Gfx_AllocDisplayList(30 * sizeof(Gfx)); // PORT: 30 commands (was 240 N64 bytes)
        state->gfx = gfx;
        DisplayList_BuildScrollingDualTexture(gfx, addresses);
    }
}
