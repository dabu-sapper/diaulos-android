#include "global.h"
#include "72540.h"

// PORT: My Room's model table (func_80071940 clears it and func_80071984 fills it). The lifter sized it at 0x150
// bytes, short of the 0xAA8 bytes the N64 table takes (and of the host table, whose model pointers are 8 bytes).
u8 D_82409FC0[sizeof(unk_func_80071984)] __attribute__((aligned(8)));
