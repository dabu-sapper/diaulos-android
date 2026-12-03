#ifndef _STRUCTS_H_
#define _STRUCTS_H_

#include <ultra64.h>
#include "color_adjustment.h"

typedef struct {
    u8 b[4];
} B4;

typedef struct Func3EC34 {
    u8 pad[0x44];
    u8 *value44;
    s32 value48;
} Func3EC34;

typedef union {
    s32 word;
    s8 bytes[4];
} Func80041FA0State;

typedef struct {
    u16 fmt;
    u16 size;
    u16 width;
    u16 height;
    u8 *img_p;
    void *depth_p;
} GfxImage;

typedef struct {
    s32 freeSpace;
    s32 listHeadL;
    s32 listHeadR;
    s32 prev;
} MainPoolState;

typedef struct {
    s32 a;
    s32 b;
    s32 c;
    s32 d;
} Quad800548C4;

typedef struct Result_8004B9E0 {
    s32 value;
} Result_8004B9E0;

typedef unsigned int S1_uintptr_t;

typedef struct S1_MemoryBlock {
    /* 0x00 */ struct S1_MemoryBlock *next;
    /* 0x04 */ u32 size;
} S1_MemoryBlock;

struct S1_MainPoolBlock;
typedef void (*S1_AllocateFunc)(struct S1_MainPoolBlock *, u32);
typedef struct S1_MainPoolBlock {
    struct S1_MainPoolBlock *prev;
    struct S1_MainPoolBlock *next;
    S1_AllocateFunc func;
    s32 arg;
} S1_MainPoolBlock;

typedef struct S1_MainPoolState {
    s32 freeSpace;
    S1_MainPoolBlock *listHeadL;
    S1_MainPoolBlock *listHeadR;
    struct S1_MainPoolState *prev;
} S1_MainPoolState;

typedef struct S1_arg1_func_80019420 {
    /* 0x00 */ s8 unk_00;
    /* 0x02 */ s16 unk_02;
    /* 0x04 */ void *unk_04;
} S1_arg1_func_80019420;

typedef struct S1_unk_D_800A7440 {
    /* 0x00 */ s16 x1;
    /* 0x02 */ s16 y1;
    /* 0x04 */ s16 x2;
    /* 0x06 */ s16 y2;
} S1_unk_D_800A7440;

typedef struct TextureRenderHeader {
    u16 width;
    u16 height;
    u8 format;
    u8 size;
    u16 unk_06;
} TextureRenderHeader;

typedef struct S1_UnkStruct80001380 {
    OSMesg mesg;
    OSMesgQueue queue;
    u16 state;
    u16 notifyFlag;
    OSTask task;
    char unk60[0x8];
} S1_UnkStruct80001380;

struct S1_unk_D_86002F58_004_000_000;
struct S1_unk_D_86002F58_004_000_004;
struct S1_unk_D_86002F58_004_000_00C;
struct S1_unk_D_86002F58_004_000_00C_028;
struct S1_unk_D_86002F58_004_000_010;
struct S1_unk_D_86002F58_004_000_010_024;
struct S1_unk_D_86002F58_004_000_040_004;

typedef struct S1_unk_D_86002F58_004_000_000 S1_unk_D_86002F58_004_000_000;
typedef struct S1_unk_D_86002F58_004_000_004 S1_unk_D_86002F58_004_000_004;
typedef struct S1_unk_D_86002F58_004_000_00C S1_unk_D_86002F58_004_000_00C;
typedef struct S1_unk_D_86002F58_004_000_00C_028 S1_unk_D_86002F58_004_000_00C_028;
typedef struct S1_unk_D_86002F58_004_000_010 S1_unk_D_86002F58_004_000_010;
typedef struct S1_unk_D_86002F58_004_000_010_024 S1_unk_D_86002F58_004_000_010_024;
typedef struct S1_unk_D_86002F58_004_000_040_004 S1_unk_D_86002F58_004_000_040_004;

typedef S1_unk_D_86002F58_004_000_00C_028 *(*S1_unk_D_86002F58_004_000_00C_028_func)(s32, s32);

struct S1_unk_D_86002F58_004_000_000 {
    /* 0x00 */ u8 unk_00;
    /* 0x01 */ u8 unk_01;
    /* 0x02 */ u8 unk_02;
    /* 0x03 */ u8 unk_03;
    /* 0x04 */ struct S1_unk_D_86002F58_004_000_000 *unk_04;
    /* 0x08 */ struct S1_unk_D_86002F58_004_000_000 *unk_08;
    /* 0x0C */ S1_unk_D_86002F58_004_000_00C *unk_0C;
    /* 0x10 */ S1_unk_D_86002F58_004_000_010 *unk_10;
    /* 0x14 */ s32 unk_14;
};

struct S1_unk_D_86002F58_004_000_004 {
    /* 0x00 */ struct S1_unk_D_86002F58_004_000_004 *unk_00[4];
    /* 0x10 */ struct S1_unk_D_86002F58_004_000_00C *unk_10;
    /* 0x14 */ S1_unk_D_86002F58_004_000_010 *unk_14;
};

struct S1_unk_D_86002F58_004_000_00C {
    /* 0x00 */ S1_unk_D_86002F58_004_000_004 unk_00;
    /* 0x18 */ char unk_18[0x10];
    /* 0x28 */ S1_unk_D_86002F58_004_000_00C_028_func unk_28;
};

struct S1_unk_D_86002F58_004_000_00C_028 {
    /* 0x00 */ char pad0[4];
    /* 0x04 */ u8 unk_04;
    /* 0x05 */ u8 unk_05;
    /* 0x06 */ char pad6[6];
    /* 0x0C */ s32 *unk_0C;
    /* 0x10 */ s32 *unk_10;
};

struct S1_unk_D_86002F58_004_000_010_024 {
    /* 0x00 */ u16 unk_00;
    /* 0x02 */ char unk02[0x6];
    /* 0x08 */ struct S1_unk_D_86002F58_004_000_004 *unk_08;
};

struct S1_unk_D_86002F58_004_000_010 {
    /* 0x00 */ u8 configFlags;
    /* 0x01 */ u8 pendingFlags;
    /* 0x02 */ u8 activeVariant;
    /* 0x04 */ s32 framebuffers[1];
    /* 0x08 */ char pad8[0x10];
    /* 0x18 */ s32 backgroundBuffer;
    /* 0x1C */ s32 frameResultSize;
    /* 0x20 */ s32 backgroundResultSize;
    /* 0x24 */ S1_unk_D_86002F58_004_000_010_024 *lastLoadedFragment;
    /* 0x28 */ s32 backgroundResult;
    /* 0x2C */ ColorAdjustment colorAdjust;
    /* 0x30 */ OSMesgQueue frameQueue;
    /* 0x48 */ OSMesg frameMsgBuf;
    /* 0x4C */ char pad4C[0x4];
    /* 0x50 */ OSMesgQueue backgroundQueue;
    /* 0x68 */ OSMesg backgroundMsgBuf;
    /* 0x6C */ char pad6C[0x4];
};

struct S1_unk_D_86002F58_004_000_040_004 {
    /* 0x00 */ s16 unk_00;
    /* 0x02 */ char unk02[0x2];
    /* 0x04 */ s16 unk_04;
    /* 0x06 */ s16 unk_06;
    /* 0x08 */ u16 unk_08;
    /* 0x0A */ u16 unk_0A;
    /* 0x0C */ u32 unk_0C;
    /* 0x10 */ u32 unk_10;
    /* 0x14 */ u32 unk_14;
    /* 0x18 */ u32 unk_18;
};

// The display object (a model instance: graph node, animation, transform, anchors); was in 229E0.h
typedef struct S1_unk_D_86002F58_004_000_040_raw S1_unk_D_86002F58_004_000_040_raw;
typedef union S1_unk_D_86002F58_004_000_040_raw_08 S1_unk_D_86002F58_004_000_040_raw_08;
union S1_unk_D_86002F58_004_000_040_raw_08 {
    struct {
        s16 unk_00;
        s16 unk_02;
    };
    s32 raw;
};
struct S1_unk_D_86002F58_004_000_040_raw {
    /* 0x00 */ s16 unk_00;
    /* 0x04 */ S1_unk_D_86002F58_004_000_040_004* unk_04;
    /* 0x08 */ S1_unk_D_86002F58_004_000_040_raw_08 unk_08;
    /* 0x0C */ s32 unk_0C;
    /* 0x10 */ char unk10[0x2];
    /* 0x12 */ u16 unk_12;
};
typedef struct S1_unk_D_86002F58_004_000_040 S1_unk_D_86002F58_004_000_040;
typedef struct S1_unk_D_86002F58_004_000 S1_unk_D_86002F58_004_000;
typedef struct S1_unk_D_86002F58_004_000_054 S1_unk_D_86002F58_004_000_054;
typedef struct S1_unk_D_86002F58_004_000_0A8 S1_unk_D_86002F58_004_000_0A8;
typedef struct S1_unk_D_86002F58_004_000_054_004 S1_unk_D_86002F58_004_000_054_004;
struct S1_unk_D_86002F58_004_000_040 {
    /* 0x00 */ s16 unk_00;
    /* 0x04 */ S1_unk_D_86002F58_004_000_040_004* unk_04;
    /* 0x08 */ s32 unk_08;
    /* 0x0C */ u32 unk_0C;
    /* 0x10 */ char unk10[0x2];
    /* 0x12 */ u16 unk_12;
};
struct S1_unk_D_86002F58_004_000_054 {
    /* 0x00 */ s16 unk_00;
    /* 0x02 */ u16 unk_02; // bit 0: the event track is held (fragment79's func_84111E50 / func_84111E80 skip it)
    /* 0x04 */ S1_unk_D_86002F58_004_000_054_004* unk_04;
    /* 0x08 */ s16 unk_08;
    /* 0x0A */ u16 unk_0A;
};
struct S1_unk_D_86002F58_004_000_0A8 {
    /* 0x00 */ u16 unk_00;
    /* 0x02 */ u8 unk_02;
    /* 0x04 */ Vec3f unk_04;
};
struct S1_unk_D_86002F58_004_000 {
    /* 0x000 */ S1_unk_D_86002F58_004_000_000 unk_000;
    /* 0x018 */ s16 animType; // Model_InitDisplayObject's arg1
    /* 0x01A */ s16 modelId; // Model_InitDisplayObject's arg2; a species id in most battle-scene consumers
    /* 0x01C */ u8 textureMode; // Model_SetMaterialTextureMode
    /* 0x01D */ u8 materialAlpha; // Model_SetMaterialAlpha
    /* 0x01E */ Vec3s unk_01E;			//	total Rotation
    /* 0x024 */ Vec3f unk_024;			//	global Position
    /* 0x030 */ Vec3f unk_030;			//	scale
    /* 0x03C */ Color_RGBA8_u32 unk_03C;
    /* 0x040 */ S1_unk_D_86002F58_004_000_040 unk_040;
    /* 0x054 */ S1_unk_D_86002F58_004_000_054 unk_054;
    /* 0x060 */ MtxF unk_060;
    /* 0x0A0 */ Color_RGBA8_u32 unk_0A0;    //  vertex color ?
    /* 0x0A4 */ char unk0A4[2];
    /* 0x0A6 */ u8 poolIndex; // stable index into the shared displayObjectPool; GeoRender_RecordAnchorPosition/etc.
    /* 0x0A7 */ u8 anchorCount; // GeoRender_RecordAnchorPosition/FindAnchorPosition; caps at 0xC (12)
    /* 0x0A8 */ S1_unk_D_86002F58_004_000_0A8 anchors[1]; // declared size undersells - indexed up to anchorCount (max 12)
    /* 0x0B8 */ char unk0B8[0x24];
    /* 0x0DC */ Vec3f unk_0DC;
    /* 0x0E0 */ char unk0E0[0x4];
    /* 0x0EC */ Vec3f unk_0EC;
    /* 0x0F8 */ char unk0F8[0x4];
    /* 0x0FC */ Vec3f unk_0FC;
    /* 0x108 */ char unk108[0x60];
};
struct S1_unk_D_86002F58_004_000_054_004 {
    /* 0x00 */ s16 unk_00;
    /* 0x02 */ char unk_02[0x2];
    /* 0x04 */ s16 unk_04;
    /* 0x06 */ s16 unk_06;
    /* 0x08 */ u16 unk_08;
    /* 0x0A */ u16 unk_0A;
    /* 0x0C */ void* unk_0C;
    /* 0x10 */ void* unk_10;
};

#endif // _STRUCTS_H_
