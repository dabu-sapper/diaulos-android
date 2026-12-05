// Synthetic ROM data only: a byte stream starts at a preceding symbol's N64 end,
// while the host buffers intentionally have unrelated storage and padding.
#include "data_lift.h"
#include <assert.h>
#include <stdio.h>

static uint8_t rom[64] = {
    [8] = 0x80, [11] = 0x10, [15] = 0x17,
    [16] = 0x21, [17] = 0x22, [18] = 0x23, [19] = 0xff,
    [32] = 0x80, [35] = 0x10, // pointer to the new stream
    [36] = 0x80, [39] = 0x40, // genuine end of the image
};
static uint8_t preceding[32], last[8];
static uint8_t* pointers[2];
const uint8_t* Port_RomBytes(void) { return rom; }
size_t Port_RomLength(void) { return sizeof rom; }
void Port_RegisterWordArray(const void* p, unsigned long n, int size) { (void)p; (void)n; (void)size; }

const LiftType gLiftTypes[] = { {1, 1, 0, 1}, {4, sizeof(void*), 1, 1}, {2, 2, 2, 1} };
const uint32_t gLiftTypeCount = 3;
const int32_t gLiftGfxType = -1;
const LiftOp gLiftOps[] = {
    {LIFT_SCALAR, 0, 0, 1, 1, 1, 1, -1},
    {LIFT_PTR, 0, 0, 4, 1, 4, sizeof(void*), 0},
    {LIFT_SCALAR, 0, 0, 2, 1, 2, 2, -1},
};
const LiftSym gLiftSyms[] = {
    {0x80000008, 8, 8, 0, 0, 0, 8, preceding},
    {0x80000020, 8, 2, 1, 0, 0, 32, pointers},
    {0x80000038, 8, 8, 0, 0, 0, 56, last},
};
const uint32_t gLiftSymCount = 3;
const LiftImage gLiftImages[] = { {"fixture", 0x80000000, 0} };
const uint32_t gLiftImageCount = 1;
const uint32_t gLiftBounds[] = {0x80000008, 0x80000010, 0x80000014, 0x80000020, 0x80000038, 0x80000040};
const uint32_t gLiftBoundCount = 6;
const LiftFunc gLiftFuncs[] = {{0, NULL}}, gLiftHostData[] = {{0, NULL}};
const uint32_t gLiftFuncCount = 0, gLiftHostDataCount = 0;
const LiftPart gLiftParts[] = {{0x80000000, sizeof rom, 0, 0}};
const uint32_t gLiftPartCount = 1;

int main(void) {
    Lift_LoadImage(0);
    assert(pointers[0] != preceding + 8);
    assert(pointers[0][0] == 0x21 && pointers[0][3] == 0xff);
    assert(pointers[1] == last + 8);
    // The same N64 start can be requested as raw bytes and as a typed record.
    // Returning the earlier byte representation skips endian conversion/relocation.
    uint16_t* words = Lift_ResolveAs(0x80000010, 2);
    assert(words != (void*)pointers[0] && words[0] == 0x2122);
    // Host-written numeric buffers must bypass the graphics raw-byte swap.
    // Declaring an effect matrix as bytes incorrectly opts it into that swap.
    assert(Lift_IsRaw(pointers[0]));
    assert(!Lift_IsRaw(words));
    assert(Lift_ResolveAs(0x80000010, 2) == words);
    assert(Lift_ResolveAs(0x80000010, 0) == pointers[0]);
    // A named byte block also needs a separate pointer-bearing representation.
    uint8_t** typed = Lift_ResolveAs(0x80000008, 1);
    assert(typed != (void*)preceding && *typed == pointers[0]);
    // Resetting the image must preserve pointer identity and restore the stream.
    uint8_t* stream = pointers[0];
    stream[0] = 0;
    Lift_LoadImage(0);
    assert(pointers[0] == stream && stream[0] == 0x21);
    puts("data lifter boundary/reset checks passed");
}
