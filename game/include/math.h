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


/* Decomp additions (sync): types and declarations the port header did not have yet. */
#ifndef M_PI // PORT: libultra's PR/gu.h defines it; libultraship's does not
#define M_PI 3.14159265358979323846
#endif
#define M_PI_F ((f32)M_PI)               // 3.1415927f
#define TWO_PI_F ((f32)(2 * M_PI))       // 6.2831855f
#define HALF_PI_F ((f32)(M_PI / 2))      // 1.5707964f
#define DEG_TO_RAD(deg) ((f32)((deg) * (M_PI / 180)))
#define DEG_TO_BINANG(deg) ((deg) * 0x10000 / 360)

#endif // _MATH_H_
