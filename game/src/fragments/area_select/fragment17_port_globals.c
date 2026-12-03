// PORT: fragment17 data the lifter cannot convert whole; owned here at host size.
#include "global.h"

// Render state for the area-select sprite slots (func_8220B... in 11A7F0). The lifter cut
// this display list after its first command. Same seven commands as retail
// 0x8220E010..0x8220E047.
Gfx D_8220E010[] = {
    gsDPPipeSync(),
    gsDPSetCycleType(G_CYC_1CYCLE),
    gsDPSetTexturePersp(G_TP_NONE),
    gsDPSetCombine(0x309661, 0x552EFF7F),
    gsSPSetOtherMode(G_SETOTHERMODE_L, G_MDSFT_RENDERMODE, 29, 0x00504240),
    gsSPGeometryMode(G_ZBUFFER | G_LIGHTING, 0),
    gsSPEndDisplayList(),
};
