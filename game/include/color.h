#ifndef _COLOR_H_
#define _COLOR_H_

#include <ultra64.h>

typedef struct Color_RGB8 {
    /* 0x0 */ u8 r;
    /* 0x1 */ u8 g;
    /* 0x2 */ u8 b;
} Color_RGB8; // size = 0x3

typedef struct Color_RGBA8 {
    /* 0x0 */ u8 r;
    /* 0x1 */ u8 g;
    /* 0x2 */ u8 b;
    /* 0x3 */ u8 a;
} Color_RGBA8; // size = 0x4

typedef struct Color_RGB16 {
    /* 0x0 */ s16 r;
    /* 0x2 */ s16 g;
    /* 0x4 */ s16 b;
} Color_RGB16; // size = 0x6

typedef union Color_RGBA8_u32 {
    struct {
#if defined(__BYTE_ORDER__) && __BYTE_ORDER__ == __ORDER_LITTLE_ENDIAN__
        // PORT: the game writes .rgba as the number 0xRRGGBBAA and reads the bytes by name, which agree on the
        // big-endian N64; on a little-endian host the named bytes are laid out in reverse to keep them agreeing
        // (as Plethron does).
        u8 a, b, g, r;
#else
        u8 r, g, b, a;
#endif
    };
    u32 rgba;
} Color_RGBA8_u32; // size = 0x4

typedef struct Color_RGBf {
    f32 r, g, b;
} Color_RGBf; // size = 0xC

typedef struct Color_RGBAf {
    f32 r, g, b, a;
} Color_RGBAf; // size = 0x10

#endif // _COLOR_H_
