// PORT: fragment17 data the lifter cannot convert whole; owned here at host size.
#include "global.h"
#include "4EE50.h" // PORT: unk_func_80050528

// Game Boy cartridge entry per controller port (F822015B4_Entry, 0x14 bytes; func_822015B4 fills all four). The lifter
// made D_8220E310 an alias 26 bytes into the 34-byte block of D_8220E2F6, so the entries overran it (the main menu
// drew garbage with a cartridge in); D_8220E338 is entry 2 on the N64.
u8 D_8220E310[4 * 0x14];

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

// PORT: the last word of the 0x18-byte scene record at D_8220EB80 (func_82206854 stores its arg2, func_822085EC
// starts the "mo_l" flash when it is set). The decomp has no symbol for it, so nothing lifts it.
s32 D_8220EB94;

// PORT: the animation cursors func_8220792C gives six image nodes of the D_8220DA1C tree (D_822105A0, AC, B8, C4, D0, DC on the
// N64, 0xC bytes each). The host cursor holds a pointer and is 0x10 bytes, so in the lifted block each one overran the
// next and the last wrote a pointer over D_822105E8, the "mo_l" flash state: the flash ran at once, set D_8220EB90
// and showed the MOBILE STADIUM entry.
unk_func_80050528 gFragment17ImageCursors[6];
