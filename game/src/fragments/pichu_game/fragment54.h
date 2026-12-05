#ifndef _FRAGMENT54_H_
#define _FRAGMENT54_H_

#include "global.h"
#include "geo.h"
#include "72C30.h"

typedef u8 Fragment54Model[0x168];


typedef struct {
    /* 0x00 */ s32 unk00[3];
    /* 0x0C */ s32 xC;
    /* 0x10 */ s32 unk10[2];
    /* 0x18 */ s32 x18;
    /* 0x1C */ s32 unk1C[9];
    /* 0x40 */ s32 x40[7];
    /* 0x5C */ s32 x5C;
    /* 0x60 */ s32 x60[10];
    /* 0x88 */ s32 x88;
    /* 0x8C */ s32 unk8C[2];
    /* 0x94 */ s32 x94;
    /* 0x98 */ s32 x98;
} St54Game;

typedef struct {
    s32 x0; s32 x4; s32 x8; s32 xC; s32 x10; s32 x14; s32 x18; s32 x1C;
    s32 x20; s32 x24; s32 x28[6]; s32 x40; s32 x44; s32 x48; s32 x4C; s32 x50; s32 x54;
} Rec54;

typedef struct {
    s32 x0; s32 x4; s32 x8; s32 xC; s32 x10; s32 pad14[18]; s32 x5C; s32 pad60[12]; s32 x90;
} St54;

typedef struct F54Ret { s32 a; } F54Ret;

typedef struct {
    /* 0x00 */ s32 alpha;   // D_86607224
    /* 0x04 */ s16 scroll;  // D_86607228
    /* 0x06 */ s16 pad6;
    /* host-only layout: the words after these (D_8660722C, D_86607230, the glow D_86607238) are their own globals */
} Frag54Bss7224;

/* PORT: the fragment's state block (N64 0x86606788..0x86606830, 0xA8 bytes). The decomp kept each word as a global and
 * read it by N64 offset from D_86606788 (S54, G54, &D_86606788 + n); here they are one object, so those offsets hold.
 * Every field is a 4-byte scalar: no pointers, so the N64 offsets are the host offsets. */
typedef struct Pichu54Game {
    /* 0x00 */ u8 unk_00;       // D_86606788
    /* 0x01 */ u8 pad_01[3];
    /* 0x04 */ s32 unk_04;      // D_8660678C
    /* 0x08 */ s32 unk_08;      // D_86606790
    /* 0x0C */ s32 unk_0C;
    /* 0x10 */ s32 unk_10;      // D_86606798
    /* 0x14 */ s32 unk_14;      // D_8660679C
    /* 0x18 */ s32 unk_18;      // D_866067A0
    /* 0x1C */ f32 eye[1];      // D_866067A4: camera eye x (y, z are view[0..1])
    /* 0x20 */ f32 view[15];    // D_866067A8: eye y z, look-at x y z, ...
    /* 0x5C */ s32 unk_5C[6];   // D_866067E4
    /* 0x74 */ s32 unk_74;      // D_866067FC
    /* 0x78 */ s32 unk_78[2];
    /* 0x80 */ s32 unk_80;      // D_86606808
    /* 0x84 */ s32 unk_84;      // D_8660680C
    /* 0x88 */ s32 unk_88;
    /* 0x8C */ s32 unk_8C;      // D_86606814
    /* 0x90 */ s32 unk_90;
    /* 0x94 */ s32 unk_94;      // D_8660681C
    /* 0x98 */ s32 unk_98;
    /* 0x9C */ s32 unk_9C;      // D_86606824
    /* 0xA0 */ s32 unk_A0;
    /* 0xA4 */ s32 unk_A4;      // D_8660682C
} Pichu54Game;
extern Pichu54Game gPichu54Game;
// The decomp's names for the words of the block (all N64-offset reads start from D_86606788).
#define D_86606788 (*(u8 *)&gPichu54Game)
#define D_8660678C (gPichu54Game.unk_04)
#define D_86606790 (gPichu54Game.unk_08)
#define D_86606798 (gPichu54Game.unk_10)
#define D_8660679C (gPichu54Game.unk_14)
#define D_866067A0 (gPichu54Game.unk_18)
#define D_866067A4 (gPichu54Game.eye)
#define D_866067A8 (gPichu54Game.view)
#define D_866067E4 (gPichu54Game.unk_5C)
#define D_866067FC (gPichu54Game.unk_74)
#define D_86606808 (gPichu54Game.unk_80)
#define D_8660680C (gPichu54Game.unk_84)
#define D_86606814 (gPichu54Game.unk_8C)
#define D_8660681C (gPichu54Game.unk_94)
#define D_86606824 (gPichu54Game.unk_9C)
#define D_8660682C (gPichu54Game.unk_A4)

/* Function prototypes */
void func_86600020(s32 arg0, s32 arg1);
void func_86600160(s32 arg0, s32 arg1);
void func_86600678(void);
void func_86600E00(void);
void func_86600EEC(void);
void func_86602260(s32 arg0, S1_unk_D_86002F58_004_000 *arg1);
void func_866023F4(s32 mode, S1_unk_D_86002F58_004_000 *arg1);
s32 func_8660265C(s32 arg0, void *arg1);
s32 func_866026B8(s32 arg0, SceneDirectionalLight *arg1);
s32 func_86602720(s32 arg0, SceneDirectionalLight *arg1);
void func_8660278C(void);
void func_86603100(void);
void func_86603108(void);
void func_86603604(void);
void func_86604084(void);
void func_866040B8(void);
void func_86604370(void);
void func_866044F0(void);
void func_8660484C(void);
void func_866048EC(void);
s32 func_86604954(void);
void func_866049D4(void);
void func_86605098(void);
void func_866055C8(void);
s32 func_866056B8(void);
void func_86605ABC(void);
void func_86605D5C(void);
void func_86605DCC(void);
s32 func_86605F04(s32 arg0);
s32 fragment54_main(s32 arg0, void *arg1);


void func_86600298(void);
void func_86600C70(s32 arg0);
void func_86600CC4(void);
void func_86601188(s32 arg0, s32 arg1);
void func_86601398(s32 arg0);
void func_86601408(s32 arg0);
void func_866016D0(s32 arg0);
void func_866017E0(s32 arg0);
void func_86601A04(S1_unk_D_86002F58_004_000 *arg0, s32 arg1);
s32 func_86601C98(void *arg0v, s32 arg1);
void func_86601F70(void *arg0, s32 arg1);
void func_86602828(void);
void func_866061E0(void);


extern s32 D_866066F0;
extern s32 D_866066F4[];
extern s32 D_8660670C;
extern s32 D_86606710;
extern s32 D_86606714;
extern s32 D_86606720;
extern s32 D_86606724;
extern s32 D_86606728;
extern s32 D_8660672C;
extern s32 D_86606738;
extern f32 D_8660673C;
extern s32 D_86606744;
extern s32 D_86606748;
extern s32 D_8660674C;
extern f32 D_86606750;
extern f32 D_86606884[];

extern MinigameSession *D_86607230; // PORT: the mini-game session (its scalars are read at N64 offsets, e.g. +0x2180)

#include "fragment64_shared.h"
#include "fragments/minigame_shared_library/fragment64.h"
extern s32 D_8660AAEC[5];
extern MinigamePlayerGlow D_86607238; // PORT: host-sized (func_87F0D48C)
extern FadeTimer D_86607310;
extern MinigameInstructions D_86607320;
extern Fragment64PanelState D_86607358;

// PORT: graph containers (GeoNode_CreateContainer): host nodes are bigger than the N64 ones
extern S1_GraphNode D_866071A0[1];
extern S1_GraphNode D_866071B8[1];
extern S1_GraphNode D_866071D0[1];
extern S1_GraphNode D_866071E8[1];
extern S1_GraphNode D_86607200[1];

#endif // _FRAGMENT54_H_
