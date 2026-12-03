// PORT: fragment34 (trade machine) globals owned here at host size.
#include "global.h"
#include "fragment34.h"

Fragment34State *D_8850D6D0; // the lifter gave this 4-byte pointer slot 8 bytes shared with D_8850D6D4
unk_D_885229B0 D_885229B0[4]; // the four slot records at host size (the lifter gave one 0x194-byte record)
void *D_88523000;
void *D_88523004;
GfxImage *D_8852304C;

// PORT: cable animation records. The lifter sized each of these at 4 bytes (the first
// field it saw accessed), so the two 0x50-byte ball records (func_88509418) ran into the
// two 0x24-byte cable light records (func_885084EC) and the trade never left sequence
// state 10. C-owned at their N64 sizes.
u8 D_88523050[2 * 0x50];
u8 D_88523100[2 * 0x24];
unk_D_88523148 D_88523148;
