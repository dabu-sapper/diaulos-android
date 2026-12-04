#ifndef _FRAGMENT23_H_
#define _FRAGMENT23_H_

#include "global.h"
#include "4EE50.h" // PORT: UiNode

typedef struct {
    /* 0x00 */ s16 angle;
    /* 0x02 */ s16 unk_02;
    /* 0x04 */ s16 x;
    /* 0x06 */ s16 y;
    /* 0x08 */ s16 dx;
    /* 0x0A */ s16 dy;
    /* 0x0C */ Vec2s unitPos; // the 'GBU' Game Boy unit's layout position
} Node_82A005D8; // size = 0x10

// The screen's setup state (0x82A01990, 0x34 bytes on the N64; func_82A00C84 fills it). PORT: a host struct owned by
// fragment23_code.c: the N64 code reached it through D_82A01990..D_82A019C0 by offset and kept the layouts and node
// trees in s32 words.
typedef struct Unk82A01990 {
    /* 0x00 */ s32 sel;            // the controller port the screen points at (fragment23_main's arg0)
    /* 0x04 */ s32 count;          // MSG0 shows text entry count - 1; hidden when count <= 0 (arg1)
    /* 0x08 */ s16 cursorX;        // the blinking image 0x74 over the selected port's controller
    /* 0x0A */ s16 cursorY;
    /* 0x0C */ Vec2s points[4];    // per port: where the cable band ends (the 'PLG1'..'PLG4' node position)
    /* 0x1C */ void *modelA;       // layout scripts 0x24, 0xD and 0x14 of archive 6
    /* 0x20 */ void *modelB;
    /* 0x24 */ void *modelC;
    /* 0x28 */ UiNode *sceneA;     // their node trees
    /* 0x2C */ UiNode *sceneB;
    /* 0x30 */ UiNode *sceneC;
} Unk82A01990; // size = 0x34 on the N64

// One per controller port at 0x82A01A08 (func_82A00BF4 fills them).
typedef struct Fragment23PortStatus {
    /* 0x0 */ s8 pak;      // func_8005D8CC: 2 shows the Game Boy unit
    /* 0x1 */ u8 cart;     // func_8005D92C: the cartridge kind; chooses the 'GBU' image
    /* 0x2 */ u8 present;  // the controller is plugged in (bit of func_800060E8)
    /* 0x3 */ u8 pad;
} Fragment23PortStatus; // size = 0x4

/* Function prototypes */
s32 func_82A00178(s32 arg0, UiNode *arg1);
s32 func_82A005D8(s32 arg0, UiNode *arg1);
s32 func_82A00784(s32 arg0, UiNode *arg1);
s32 func_82A007A0(s32 arg0, UiNode *arg1);
s32 func_82A0083C(s32 arg0, UiNode *arg1);
s32 func_82A0089C(s32 arg0, UiNode *arg1);
s32 func_82A00A90(Fragment23PortStatus *arg0);
s32 func_82A00ABC(s32 arg0, UiNode *arg1);
void func_82A01098(void);
void func_82A016C4(void);
s32 fragment23_main(uintptr_t arg0, uintptr_t arg1);


void func_82A00020(void);
s32 func_82A009A0(s32 arg0);
s32 func_82A00A04(s32 arg0, s32 arg1);
void func_82A00C84(s32 arg0, s32 arg1);
void func_82A011E4(s32 arg0, s16 arg1, s32 arg2);
void func_82A015C0(void);

#endif // _FRAGMENT23_H_
