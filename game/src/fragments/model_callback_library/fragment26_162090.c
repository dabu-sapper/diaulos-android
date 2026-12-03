#include "global.h"
#include "fragment26.h"
#include "port_endian.h"
// PORT: the data lifter (src/port/data_lift.h); Port_VIsRaw is declared in memmap.h
int Lift_IsRaw(const void *host);
int Lift_ScalarSize(const void *host);
int Lift_IsLifted(const void *host);

// PORT: count words of the callback data at data, as N64 addresses (zero-extended). Model data (raw ROM bytes, or
// lifted byte data) is big-endian; lifted data typed as 32-bit words is in host order; anything else is host words.
// The words stay N64 addresses: the display list translator resolves them when it draws (segment, fragment link and
// data-blob addresses alike), so nothing is cached that a model loaded in the same place later would make stale.
void Port_PdlWords(const void *data, uintptr_t *out, s32 count) {
    const u8 *p = data;
    s32 bigEndian;
    s32 i;

    if (p == NULL) {
        for (i = 0; i < count; i++) {
            out[i] = 0;
        }
        return;
    }
    bigEndian = Port_VIsRaw(p) || Lift_IsRaw(p) || (Lift_ScalarSize(p) != 4 && Lift_IsLifted(p));
    for (i = 0; i < count; i++) {
        out[i] = bigEndian ? Port_ReadBE32(p + i * 4) : ((const u32 *)p)[i];
    }
}

DisplayListAddresses26 Port_PdlAddresses(const void *data) {
    DisplayListAddresses26 addresses;

    Port_PdlWords(data, (uintptr_t *)&addresses, 10);
    return addresses;
}

/**
 * Writes a display list that calls segments[0], loads one 32x64 I16-sized texture block from textures[index], sets up
 * the render tile, then calls segments[1]. Built by DisplayList_InitIndexedTextureSegment. Same body as Stadium 1's
 * DisplayList_BuildIndexedTextureSegment (model_callback_library_2554C0.c there).
 */
Gfx* DisplayList_BuildIndexedTextureSegment(Gfx* gfx, DisplayListAddresses26* addresses, s32 index) {
    gSPDisplayList(gfx++, addresses->segments[0]);
    gDPSetTextureImage(gfx++, G_IM_FMT_I, G_IM_SIZ_16b, 1, addresses->textures[index]);
    gDPSetTile(gfx++, G_IM_FMT_I, G_IM_SIZ_16b, 0, 0x0000, G_TX_LOADTILE, 0, G_TX_NOMIRROR | G_TX_CLAMP, G_TX_NOMASK, G_TX_NOLOD, G_TX_NOMIRROR | G_TX_CLAMP, G_TX_NOMASK, G_TX_NOLOD);
    gDPLoadSync(gfx++);
    gDPLoadBlock(gfx++, 7, 0, 0, 0x3FF, 0x200);
    gDPPipeSync(gfx++);
    gDPSetTile(gfx++, G_IM_FMT_I, G_IM_SIZ_8b, 4, 0, 0, 0, G_TX_CLAMP, 0, 0, G_TX_CLAMP, 0, 0);
    gDPSetTileSize(gfx++, 0, 0, 0, 0x7C, 0xFC);
    gSPDisplayList(gfx++, addresses->segments[1]);
    gSPEndDisplayList(gfx++);
    return gfx;
}

// PORT: Gfx_AllocDisplayList is declared in port_types.h; D_80094904 (u16) in 229E0.h

/**
 * Geo callback. On the build pass (arg0 == 2) allocates a display list and fills it with
 * DisplayList_BuildIndexedTextureSegment, picking texture D_80094904 & 7, so the texture cycles through 8 frames as
 * the global frame counter advances.
 */
void DisplayList_InitIndexedTextureSegment(s32 arg0, DisplayListState26* state) {
    Gfx* gfx;
    DisplayListAddresses26 addresses;
    if (arg0 == 2) {
        addresses = Port_PdlAddresses(state->addresses); // PORT: N64 address list in the model data
        gfx = Gfx_AllocDisplayList(10 * sizeof(Gfx)); // PORT: 10 commands (was 0x50 N64 bytes)
        state->gfx = gfx;
        DisplayList_BuildIndexedTextureSegment(gfx, &addresses, D_80094904 & 7);
    }
}

/**
 * Writes a display list that calls segments[0] and then segments[1].
 */
void DisplayList_BuildTwoSegmentChain(Gfx* gfx, DisplayListAddresses26* addresses) {
    gSPDisplayList(gfx++, addresses->segments[0]);
    gSPDisplayList(gfx++, addresses->segments[1]);
    gSPEndDisplayList(gfx++);
}

/**
 * Geo callback. On the build pass allocates a small display list and fills it with DisplayList_BuildTwoSegmentChain.
 */
void DisplayList_InitTwoSegmentChain(s32 arg0, DisplayListState26* state) {
    Gfx* gfx;
    DisplayListAddresses26 addresses;
    if (arg0 == 2) {
        addresses = Port_PdlAddresses(state->addresses); // PORT: N64 address list in the model data
        gfx = Gfx_AllocDisplayList(3 * sizeof(Gfx)); // PORT: 3 commands (was 0x18 N64 bytes)
        state->gfx = gfx;
        DisplayList_BuildTwoSegmentChain(gfx, &addresses);
    }
}

/**
 * Calls the display list segments[0] only while the current model part's textureMode is 0, so the part disappears in
 * the alternate texture mode.
 */
void DisplayList_BuildConditionalSegment(Gfx* gfx, DisplayListAddresses26* addresses) {
    if (((S1_unk_D_86002F58_004_000 *)D_8009491C)->textureMode == 0) { // PORT: typed (was byte 0x1C)
        gSPDisplayList(gfx++, addresses->segments[0]);
    }
    gSPEndDisplayList(gfx++);
}

/**
 * Geo callback. Builds DisplayList_BuildConditionalSegment on the build pass.
 */
void func_810039CC(s32 arg0, DisplayListState26* state) {
    Gfx* gfx;
    DisplayListAddresses26 addresses;
    if (arg0 == 2) {
        addresses = Port_PdlAddresses(state->addresses); // PORT: N64 address list in the model data
        gfx = Gfx_AllocDisplayList(10 * sizeof(Gfx)); // PORT: was 0x50 N64 bytes
        state->gfx = gfx;
        DisplayList_BuildConditionalSegment(gfx, &addresses);
    }
}
