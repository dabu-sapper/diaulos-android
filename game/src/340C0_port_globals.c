#include "global.h"

// PORT: the GB sound engine's eight channel records (0x3C bytes each on the N64; 340C0.c and 33A40.c index them by
// that stride and, in places, as GbAudioStreamRecord). The lifter cut D_800D2B78 at the end of D_800D2B30's block, so
// every channel past the first four bytes read other objects: GbAudio_GetActiveChannelMask reported channels playing
// that never started, which held the Pokedex's input. C-owned. GbAudioStreamRecord keeps the N64 layout (the stream position is an N64 address), so one
// stride serves both views, and the decomp's names for bytes inside the records are offsets into this block.
u8 D_800D2B78[8 * 0x3C] __attribute__((aligned(16)));
