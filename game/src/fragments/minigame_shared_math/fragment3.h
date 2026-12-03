#ifndef _FRAGMENT3_H_
#define _FRAGMENT3_H_

#include "global.h"


/* The Transfer Pak save handshake fragment3_main resets and func_81A00074 runs each frame (field meanings from those
 * functions). No pointers, so the host layout is the N64's (0x1C bytes). */
typedef struct PakSaveHandshake {
    /* 0x00 */ s32 state;      // 0 start a save flush, 1 poll the pak, 2 count down
    /* 0x04 */ s32 countdown;
    /* 0x08 */ s32 result;     // -1 no pak (the flush finished without one)
    /* 0x0C */ s32 port;
    /* 0x10 */ s32 gate;       // the body runs once this counts past 3
    /* 0x14 */ s32 visible;    // the message box (func_81A0022C)
    /* 0x18 */ s32 unk_18;     // set by func_81A005F0
} PakSaveHandshake;

/* Function prototypes */
void fragment3_main(void *arg0);
s32 func_81A00074(void *arg0, s32 arg1);
void func_81A0022C(void *arg0);
void func_81A005F0(u8 *arg0);
void func_81A005FC(s32 x, s32 y, s32 width, s32 height);

#endif // _FRAGMENT3_H_
