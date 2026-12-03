#include "global.h"
#include "fragment26.h"


/**
 * Calls segments[0] only while the current model part's textureMode is 0, then always calls segments[1].
 */
void DisplayList_BuildOptionalPlusSegment(Gfx *gfx, DisplayListAddresses26 *addresses) {
    if (((S1_unk_D_86002F58_004_000 *)D_8009491C)->textureMode == 0) { // PORT: typed (was byte 0x1C)
        gSPDisplayList(gfx++, addresses->segments[0]);
    }
    gSPDisplayList(gfx++, addresses->segments[1]);
    gSPEndDisplayList(gfx++);
}

// PORT: Gfx_AllocDisplayList is declared in port_types.h
/**
 * Geo callback. Builds DisplayList_BuildOptionalPlusSegment on the build pass.
 */
void func_81003A74(s32 arg0, DisplayListState26 *state) {
    Gfx *gfx;
    DisplayListAddresses26 addresses;
    if (arg0 == 2) {
        addresses = Port_PdlAddresses(state->addresses); // PORT: N64 address list in the model data
        gfx = Gfx_AllocDisplayList(10 * sizeof(Gfx)); // PORT: was 0x50 N64 bytes
        state->gfx = gfx;
        DisplayList_BuildOptionalPlusSegment(gfx, &addresses);
    }
}
