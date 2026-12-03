#ifndef _44300_H_
#define _44300_H_

#include "global.h"

typedef struct { s32 x, y, z; } IconVector44300;

struct PokeIconSlot44300;
typedef void (*PokeIconSlotCallback44300)(struct PokeIconSlot44300 *slot);

// One icon of a func_800437B4 list (0x24 bytes on the N64).
typedef struct PokeIconSlot44300 {
    /* 0x00 */ u16 flags;      // 1: render pending, 2: unk_1C is a party record
    /* 0x02 */ s16 unk_02;     // copied to the model (func_80043A54)
    /* 0x04 */ u16 fillColor;  // clear color when there is no callback (func_80043B8C)
    /* 0x06 */ s8 frame;       // animation frame (func_80043AA0)
    /* 0x07 */ u8 pad07;
    /* 0x08 */ Vec3f rotation; // func_8004B7E0 / func_80043AEC
    /* 0x14 */ f32 scale;
    /* 0x18 */ GfxImage *image; // color image from func_800071A4
    /* 0x1C */ intptr_t unk_1C; // species, or the party record when flags & 2
    /* 0x20 */ PokeIconSlotCallback44300 callback;
} PokeIconSlot44300;

typedef struct PokeIconList44300 {
    /* 0x00 */ u16 flags;
    /* 0x02 */ s16 count;
    /* 0x04 */ s16 current;
    /* 0x06 */ s16 delay;
    /* 0x08 */ struct SceneLoadContext *loadContext;
    /* 0x0C */ PokeIconSlot44300 *slots;
    /* 0x10 */ GfxImage *depth; // shared depth image, made when arg0 is not NULL
    /* 0x14 */ u8 *geoRoot;     // func_80043714
    /* 0x18 */ u8 *model;       // D_80094CF0
} PokeIconList44300;


/* Function prototypes */
void func_80043714(PokeIconList44300 *arg0, s32 arg1, s32 arg2);
PokeIconList44300 *func_800437B4(struct SceneLoadContext *arg0, s32 arg1, s32 arg2, s32 arg3);
s32 func_80043950(PokeIconList44300 *arg0, s32 arg1, s32 arg2, intptr_t arg3);
void func_80043A0C(PokeIconList44300 *arg0, s32 arg1, s32 arg2);
void func_80043A30(PokeIconList44300 *arg0, s32 arg1, void *arg2);
s32 func_80043A54(PokeIconList44300 *arg0, s32 arg1, s16 arg2);
s32 func_80043AA0(PokeIconList44300 *arg0, s32 arg1, s16 arg2);
s32 func_80043AEC(PokeIconList44300 *arg0, s32 arg1, void *arg2);
s32 func_80043B48(PokeIconList44300 *arg0, s32 arg1, f32 arg2);
s32 func_80043B8C(PokeIconList44300 *arg0, s32 arg1, u16 arg2);
s32 func_80043BD4(PokeIconList44300 *arg0, s32 arg1, PokeIconSlotCallback44300 arg2);
void func_80043C14(PokeIconList44300 *arg0, s32 arg1);
s32 func_80043E70(PokeIconList44300 *arg0, s32 arg1);
u8 *func_8004410C(PokeIconList44300 *arg0, s32 arg1);
s32 func_80044144(PokeIconList44300 *arg0);
s32 func_8004418C(PokeIconList44300 *arg0, s32 arg1, u8 *arg2, s32 arg3);
void func_80044250(s8 value);

#endif // _44300_H_
