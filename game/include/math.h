#ifndef _MATH_H_
#define _MATH_H_

#include <ultra64.h>

// PORT: MtxF_t and MtxF (same layout) come from libultraship's fast/types.h through ultra64.h

typedef struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
} Vec3f; // size = 0xC

typedef struct Vec3s {
    /* 0x0 */ s16 x;
    /* 0x2 */ s16 y;
    /* 0x4 */ s16 z;
} Vec3s; // size = 0x6

typedef struct Vec2f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
} Vec2f; // size = 0x8

typedef struct Vec2s {
    /* 0x0 */ s16 x;
    /* 0x2 */ s16 y;
} Vec2s; // size = 0x4

#endif // _MATH_H_
