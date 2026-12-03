#include "global.h"

// PORT: the GB sound engine's eight channel records (0x3C bytes each on the N64; 340C0.c and 33A40.c index them by
// that stride and, in places, as GbAudioStreamRecord). The lifter cut D_800D2B78 at the end of D_800D2B30's block, so
// every channel past the first four bytes read other objects: GbAudio_GetActiveChannelMask reported channels playing
// that never started, which held the Pokedex's input. C-owned and sized for either view (the host record is larger).
// The sound engine itself is not ported (Port_AudioEnabled), so with it off the channels stay idle.
u8 D_800D2B78[8 * 0x48] __attribute__((aligned(16)));
