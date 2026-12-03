#include "global.h"
#include "fragment26.h"
#include <string.h>


// Texture record read by func_81005E00: a scroll multiplier and eight RGBA16 64x32 frames.
// PORT: D_8009491C and D_80094904 are declared in 229E0.h
// Loads frame (D_80094904 & 7) of arg1 as a 64x32 RGBA16 texture with an s-scroll of
// 0x4000 - unk_00 * D_80094904, unless byte 0x1C of D_8009491C is set; always ends the list.
// Same body as Pokemon Stadium 1 LoadTextureBlockWithTileSize
// (src/fragments/particle_data_library/particle_data_library_257AF0.c there), which reads
// its counter as s16; here the load is lhu, so D_80094904 is u16.
void func_81005E00(Gfx *gfx, unk_func_81005E00 *arg1) { // PORT: the decoded record (was u32 *)
    s32 var_a5;
    unk_func_81005E00 *ptr;
    s32 var_a4;
    s32 var_a3;
    s16 temp_v0;

    var_a4 = 1; // FAKE
    if (((S1_unk_D_86002F58_004_000 *)D_8009491C)->textureMode == 0) { // PORT: typed (was byte 0x1C)
        ptr = arg1;
        var_a3 = D_80094904;
        temp_v0 = 0x4000 - (ptr->unk_00 * var_a3);
        // FAKE: the var_a4/var_a3/var_a5 shuffles (and the dead var_a4 = 1 above) select the
        // target's register assignment; constants in place of them do not match.
        var_a4 = var_a3;
        var_a3 = 32;
        gDPLoadTextureBlock(gfx++, ptr->unk_04[var_a4 & 0x7], G_IM_FMT_RGBA, G_IM_SIZ_16b, 64, var_a3, 0, G_TX_NOMIRROR | G_TX_WRAP,
                            G_TX_NOMIRROR | G_TX_CLAMP, 6, 5, G_TX_NOLOD, G_TX_NOLOD);
        var_a5 = 0;
        gDPSetTileSize(gfx++, var_a5, temp_v0, var_a5, ((temp_v0 + 63) << 2), 124);
    }
    gSPEndDisplayList(gfx++);
}


// PORT: Gfx_AllocDisplayList is declared in port_types.h

void func_81005F38(s32 arg0, DisplayListState26 *state) {
    Gfx *gfx;
    unk_func_81005E00 record;
    uintptr_t words[9];

    if (arg0 == 2) {
        // PORT: the record in the model data: a big-endian s16 (and its pad), then N64 texture addresses
        Port_PdlWords(state->addresses, words, 9);
        record.unk_00 = (s16)(words[0] >> 16);
        memcpy(record.unk_04, &words[1], sizeof(record.unk_04));
        gfx = Gfx_AllocDisplayList(10 * sizeof(Gfx)); // PORT: was 0x50 N64 bytes
        state->gfx = gfx;
        func_81005E00(gfx, &record);
    }
}

// PORT: D_80094BB0 is declared in 229E0.h

s32 func_81005F80(s32 arg0, void *arg1) {
    if (arg0 == 0) {
        if (D_80094BB0 == NULL) {
            D_80094BB0 = arg1;
        }
    }
    return 0;
}
