#ifndef _4F800_H_
#define _4F800_H_

#include "global.h"

// PORT: the image animation cursor and its key list (the decomp's own structs, pokestadiumgs src/4F800.h): the cursor
// holds a pointer, so it is reached through these fields rather than N64 offsets.
typedef struct unk_func_800505AC_entry {
    /* 0x00 */ s16 unk_00; // frames
    /* 0x02 */ s16 unk_02; // value
} unk_func_800505AC_entry;

typedef struct unk_func_800505AC {
    /* 0x00 */ u16 unk_00; // flags (bit 0: hold the last entry)
    /* 0x02 */ u16 unk_02; // entry count
    /* 0x04 */ unk_func_800505AC_entry *unk_04;
} unk_func_800505AC;

typedef struct unk_func_80050528 {
    /* 0x00 */ s16 unk_00; // frame counter
    /* 0x02 */ s16 unk_02; // entry index
    /* 0x04 */ u16 unk_04; // flags (bit 0: running)
    /* 0x06 */ u8 pad_06[2];
    /* 0x08 */ unk_func_800505AC *unk_08;
} unk_func_80050528;

typedef struct Pair4EC00G { u8 bytes[4]; } Pair4EC00G;

// PORT: the UI node types (Node_8004ECD4, TreeNode_80050428) are UiNode and its kinds in 4EE50.h
#include "4EE50.h"
typedef struct unk_func_8004EC00 {
    /* 0x00 */ s16 unk_00;
    /* 0x02 */ s16 unk_02;
} unk_func_8004EC00;


typedef union UiPanelImageKey {
    struct { u16 archive, entry; } id;
    u32 packed;
} UiPanelImageKey;

typedef union UiPanelTint {
    u32 packed;
    u8 rgba[4];
    struct { u8 r, g, b, a; } channels;
} UiPanelTint;



typedef void (*CallbackThread_80050700)();

typedef void (*CallbackThread_800507B8)();

typedef struct Copy8_80050994 { u8 bytes[8]; } Copy8_80050994;

typedef struct unk_D_801281B0 {
    /* 0x0000 */ u8 pad_0000[0x21E0];
    /* 0x21E0 */ OSMesg unk_21E0[1];
    /* 0x21E4 */ OSMesgQueue unk_21E4;
    /* 0x21FC */ s32 unk_21FC;
    /* 0x2200 */ s32 unk_2200;
    /* 0x2204 */ u8 *unk_2204;
    /* 0x2208 */ Copy8_80050994 unk_2208;
} unk_D_801281B0;

/* Function prototypes */
s32 func_8004EC7C(s16 x, s16 y);
void func_8004EE30(u8 *arg0, const u8 *arg1);
void func_8004EE94(void);
void Ui_DrawMirroredTextureBorder(s32 x, s32 y, s32 width, s32 height, TextureRenderHeader *texture);
void UiPanelNode_Draw(UiNode *node, s32 x, s32 y);
void UiImageNode_SetRenderState(UiImageNode *node);
void UiImageNode_DrawTiled(UiImageNode *node, s32 x, s32 y);
void func_800501A0(UiNode *arg0, s32 arg1, s32 arg2);
void UiTextNode_Draw(UiNode *node, s32 x, s32 y);
void func_800503A4(UiNode *arg0);
UiNode *func_8005049C(UiNode *arg0, s32 arg1);
void func_800504BC(s16 *arg0);
void func_80050528(u8 *arg0);
void func_8005053C(UiImageNode *arg0, u8 *arg1);
void func_80050578(UiImageNode *arg0, void *arg1); // PORT: arg1 is an unk_func_800505AC * (was s32)
s32 UiAnimationCursor_NextFrame(u8 *cursor);
s32 UiAnimationCursor_Step(u8 *cursor);
s32 func_800506A4(UiImageNode *arg0);
void GbTower_AudioThread(s32 arg0);
void GbTower_EmuThread(s32 arg0);
u8 * GbTower_LoadPartyIcons(void);
void func_80050994(void *arg0);
void * GbTower_RecvExitMesg(void);
void func_80050B40(void *arg0);


void func_8004EC00(s32 arg0, s32 arg1);
void func_8004ECD4(UiNode *arg0, s32 arg1, s32 arg2); // PORT: typed node
void func_8004EE04(UiNode *arg0, s32 arg1, s32 arg2); // PORT: typed node
void UiImageNode_DrawUnscaled(UiImageNode *node, s32 x, s32 y); // PORT: typed node
u8 func_80050518(u8 arg0);

#endif // _4F800_H_
