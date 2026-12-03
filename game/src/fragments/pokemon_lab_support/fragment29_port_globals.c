#include "global.h"

// PORT: the Lab's asset pointers (fragment 29 bss, 0x8800ECC0-0x8800ED07: func_8004C990 results that fragments 30-34
// store and draw with). On the N64 each is a 4-byte slot and the lifter gave some of them one shared block, so host
// pointers overlapped their neighbours; they are C-owned here with their host types.
u8 *D_8800ECC0;
u8 *D_8800ECC4;
u8 *D_8800ECC8;
u8 *D_8800ECCC;
u8 *D_8800ECD0;
u8 *D_8800ECD4;
u8 *D_8800ECD8;
u8 *D_8800ECDC;
u8 *D_8800ECE0;
u8 *D_8800ECE4;
u8 *D_8800ECE8;
u8 *D_8800ECEC;
u8 *D_8800ECF0;
u8 *D_8800ECF4;
u8 *D_8800ECF8;
u8 *D_8800ECFC;
s16 *D_8800ED00;
u8 *D_8800ED04;

#include "fragment30_globals.h"
// PORT: the six Lab window slots (see LabWindowNode).
LabWindowNode D_8800ED50[6];
