// Data lifter: Stadium Zero's data, rodata and bss live in the decomp's assembly, not in C. The port defines host
// storage for every symbol the C code references (src/port/generated/lift_data.c, tools/lift/gen_lift.py) and
// fills it from the user's ROM: big-endian scalars swapped, 32-bit pointers widened and relocated to host addresses,
// function pointers mapped to the statically linked functions.
#ifndef DATA_LIFT_H
#define DATA_LIFT_H

#include <stdint.h>
#include <stddef.h>

#ifdef __cplusplus
extern "C" {
#endif

enum { LIFT_SCALAR, LIFT_PTR, LIFT_FNPTR, LIFT_MAYBEPTR, LIFT_REC, LIFT_BITS, LIFT_RAW };

typedef struct LiftType {
    uint32_t n64Size; // one element on the N64 (ILP32, big-endian)
    uint32_t hostSize;
    uint32_t opStart;
    uint32_t opCount;
} LiftType;

typedef struct LiftOp {
    int32_t kind;
    int32_t n64Off, hostOff;
    int32_t size; // scalar bytes, or the bitfield's storage unit
    int32_t count;
    int32_t n64Stride, hostStride;
    int32_t sub; // LIFT_REC: element type; LIFT_PTR: pointee type (-1 unknown)
    int32_t n64Bit, hostBit, width, isSigned; // LIFT_BITS
} LiftOp;

typedef struct LiftSym {
    uint32_t addr;   // N64 address
    uint32_t n64Ext; // bytes covered on the N64
    uint32_t count;  // elements of the type
    int32_t type;
    int32_t image;
    int32_t bss;
    uint32_t rom; // offset of the first byte in the image (decompressed)
    void* host;
} LiftSym;

typedef struct LiftImage {
    const char* name;
    uint32_t vram;
    uint32_t rom;
} LiftImage;

typedef struct LiftFunc {
    uint32_t addr;
    void* fn;
} LiftFunc;

typedef struct LiftPart {
    uint32_t vram, size, rom; // rom: offset in the (decompressed) image
    int32_t image;
} LiftPart;

#define LIFT_STORAGE(name, size) __attribute__((aligned(16))) unsigned char name[size]

extern const LiftType gLiftTypes[];
extern const uint32_t gLiftTypeCount;
extern const int32_t gLiftGfxType; // the type of display-list commands (union Gfx), or -1
extern const LiftOp gLiftOps[];
extern const LiftSym gLiftSyms[];
extern const uint32_t gLiftSymCount;
extern const LiftImage gLiftImages[];
extern const uint32_t gLiftImageCount;
extern const uint32_t gLiftBounds[];
extern const uint32_t gLiftBoundCount;
extern const LiftFunc gLiftFuncs[];
extern const uint32_t gLiftFuncCount;
// Data the port defines in C (not lifted) at the N64 address of its decomp symbol; lifted pointers to it resolve here.
extern const LiftFunc gLiftHostData[];
extern const uint32_t gLiftHostDataCount;
extern const LiftPart gLiftParts[];
extern const uint32_t gLiftPartCount;

// Fills (or resets) every symbol of an image from the ROM; bss is zeroed. Image 0 is the resident code, image n+1
// is fragment n.
void Lift_LoadImage(int image);
// PORT_LIFT_AUDIT=1: lift every image, report pointers the lifter had to redirect, exit (data_lift.c).
void Lift_AuditAll(void);
// The image whose vram slot holds addr (-1 if none).
int Lift_ImageOfAddr(uint32_t addr);
// Raw big-endian image bytes at link address addr (len bytes available), or NULL.
const uint8_t* Lift_ImageData(uint32_t addr, uint32_t len);
// Host address of an N64 address in lifted data or code (NULL if unknown). Unnamed data is lifted on first use as
// bytes.
void* Lift_Resolve(uint32_t addr);
// As Lift_Resolve, for data read as the given type (a gLiftTypeOf_* index): unnamed data there is lifted as that type,
// with its pointers followed as their pointee types (PORT_LIFT_AS in game/include/port_types.h).
void* Lift_ResolveAs(uint32_t addr, int type);
// Whether a host pointer lies in lifted data that kept its N64 (big-endian byte) form: byte-typed symbols and unnamed
// data. Display lists and geo layouts there are read as raw ROM-format data.
int Lift_IsRaw(const void* host);
// 2 / 4: host pointer into lifted data typed as 16- / 32-bit scalars (host byte order); 1: lifted data in N64 byte
// form; 0: not lifted data.
int Lift_ScalarSize(const void* host);
// The statically linked host function for an N64 function address (NULL if none).
void* Lift_FindFunc(uint32_t addr);
// As Lift_FindFunc, and also follows a `j target` jump stub at addr.
void* Lift_ResolveCode(uint32_t addr);
// Whether a host pointer lies in any lifted data (raw or typed).
int Lift_IsLifted(const void* host);
// N64 address of a host pointer into lifted data or a known function (0 if none).
uint32_t Lift_N64Addr(const void* host);

#ifdef __cplusplus
}
#endif

#endif
