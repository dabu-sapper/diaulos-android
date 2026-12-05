#ifndef _FRAGMENT17_H_
#define _FRAGMENT17_H_

#include "global.h"

typedef struct Fragment17AnimKeys {
    /* 0x0 */ s16 unk_0;
    /* 0x2 */ s16 count;
    /* 0x4 */ s16 *keys;
} Fragment17AnimKeys; // size = 0x8

typedef struct Fragment17SlideState {
    /* 0x00 */ s32 unk_00;
    /* 0x04 */ u8 *unk_04; // PORT: a pointer, func_8004D690(6) (was s32: the main menu backdrop drew from a truncated address)
    /* 0x08 */ u8 *unk_08;
    /* 0x0C */ u8 *unk_0C;
    /* 0x10 */ u8 *unk_10;
    /* 0x14 */ u8 *unk_14;
    /* 0x18 */ u8 *unk_18;
    /* 0x1C */ void *unk_1C;
    /* 0x20 */ void *unk_20;
    /* 0x24 */ s16 unk_24;
    /* 0x26 */ s16 unk_26; // PORT: D_8220E2F6 on the N64 (func_82200184 clears 0x28 bytes; func_822087xx sets it)
} Fragment17SlideState; // PORT: D_8220E2D0 (fragment17_10F9E0.c sSlideState)

typedef struct F822006CC_Particle {
    s16 unk0;
    s16 unk2;
    f32 unk4;
    s16 unk8;
    s16 unkA;
} F822006CC_Particle;

typedef struct Func82201460Record {
    s16 active;
    s16 unk02;
    u16 flags;
    s16 unk06;
    s16 unk08;
    s16 unk0A;
    s32 unk0C;
    f32 unk10;
    f32 unk14;
    s16 x;
    s16 y;
    s16 dx;
    s16 dy;
} Func82201460Record;

typedef struct Func822011ACSprite {
    u16 width;
    u16 height;
    u8 format;
    u8 size;
} Func822011ACSprite;

typedef struct F822015B4_Entry {
    /* 0x00 */ u8 unk_00; // func_8005D8CC(port)
    /* 0x01 */ u8 unk_01; // func_8005D92C(port)
    /* 0x02 */ u8 unk_02; // func_8005D948(port)
    /* 0x03 */ u8 unk_03; // func_8005DDD4(port)
    /* 0x04 */ u8 connected; // bit `port` of func_800060E8's controller bits
    /* 0x05 */ u8 status; // func_82201518(entry)
    /* 0x06 */ u16 unk_06; // first halfword of func_8005D9E0's buffer
    /* 0x08 */ s8 name[12]; // string after it
} F822015B4_Entry;

typedef struct { u8 pad[4]; } F82201960_Blob;

typedef struct { s16 x; s16 y; s16 w; s16 h; } F82201C70_Rect;

typedef struct { s16 mode; s16 flags; F82201C70_Rect current; F82201C70_Rect saved; s16 k0; s16 k1; s16 k2; s16 k3; Vec2s currentPair; Vec2s savedPair; s16 z0; s16 z1; } F82201C70_State;

// PORT: the window node is a UI panel node (4EE50.h): rect = node.x..height, pair = fillWidth/fillHeight. The decomp's
// N64-offset overlay (pad00[8], rect, pad10[0x18], pair) does not fit the host UiNode, whose pointers are 8 bytes.
#include "4EE50.h"
#include "229E0.h" // PORT: S1_unk_D_86002F58_004_000

// PORT: the render-target image of each of the three 24-byte D_8220EB98 records (the N64 keeps its address in the
// record's word at +4); C-owned so it holds a host pointer. Defined in fragment17_1162A0.c.
extern GfxImage *gFragment17PanelImages[3];
typedef UiPanelNode F82201C70_Input;

typedef struct { Vec2s origin; s16 w; s16 h; } F82201C70_NestedRect;

typedef struct { s16 mode; s16 flags; F82201C70_NestedRect current; F82201C70_NestedRect saved; s16 k0; s16 k1; s16 k2; s16 k3; Vec2s currentPair; Vec2s savedPair; s16 z0; s16 z1; } F82201C70_NestedState;

typedef struct { u8 c[4]; } F17ColorWord2E0C;

typedef struct F82202FC8_Record { u8 pad0[5]; u8 type; u8 pad6[2]; u8 payload[12]; } F82202FC8_Record;

typedef struct { s16 f0; s16 f2; } E368;

typedef struct { u8 pad[0x36]; s16 f36; s16 f38; s16 f3A; } E378;

typedef struct F17TransitionState {
    s16 state;
    s16 unk_02;
} F17TransitionState;

typedef struct F17TransitionRecord {
    s16 unk_00;
    F17TransitionState transition;
    u16 unk_06;
    s16 unk_08;
    u8 unk_0A[0xA];
    f32 unk_14;
    f32 unk_18;
    s16 unk_1C;
    s16 unk_1E;
    s16 unk_20;
    s16 unk_22;
    s16 unk_24; // PORT: D_822106D4 (the static is 0x28 bytes: D_822106D8 follows)
    s16 unk_26; // PORT: D_822106D6
} F17TransitionRecord;
extern F17TransitionRecord sTransitionRecord; // PORT: fragment17_118870.c; was the lifted D_822106B0..D_822106D7

typedef struct { s16 a; s16 b; } Pair16_b2;

typedef struct { s32 unk_0; } unk_func_82205E04_word;

typedef union unk_func_822061A8_color {
    u32 word;
    struct {
        u8 r;
        u8 g;
        u8 b;
        u8 a;
    } rgba;
} unk_func_822061A8_color;

typedef struct F17SceneHeader {
    /* 0x00 */ s16 unk_00;
    /* 0x02 */ u16 flags; // bit 0 is tested by func_82205F2C and func_82208518
    /* 0x04 */ s16 unk_04;
    /* 0x08 */ void *unk_08;
} F17SceneHeader; // size = 0xC

typedef struct F17ScenePair {
    /* 0x00 */ s32 unk_00; // D_8220EB90, tested by func_822067C4
    /* 0x04 */ u8 *unk_04; // PORT: a pointer, func_8004D690(6) (was s32: the main menu backdrop drew from a truncated address)
} F17ScenePair; // size = 0x8

extern unk_func_80050528 gFragment17ImageCursors[6]; // PORT: D_822105A0..D_822105DC (fragment17_port_globals.c)

typedef struct F17FadeClipRectangle {
    s16 x;
    s16 y;
    s16 width;
    s16 height;
} F17FadeClipRectangle;

typedef struct F17FadeClipBuffer {
    s16 count;
    F17FadeClipRectangle rectangles[100];
} F17FadeClipBuffer;

typedef struct F17FadeRenderState {
    u8 *resource; // PORT: func_8004D690(7), the backdrop image the fade draws (was s32: truncated)
    s16 alpha;
    s16 timer;
    s16 countdown;
    s16 active_buffer;
    F17FadeClipBuffer buffers[2];
} F17FadeRenderState;

typedef struct Fragment17ChoiceEntry {
    s32 enabled;
    u8 unk_04[24];
} Fragment17ChoiceEntry;
// PORT: the six choice records run from D_8220DEF4 on over D_8220DF10 and D_8220DF64, which the data lifter keeps
// apart (the decomp sizes D_8220DEF4 as one record). Read them from fragment17's loaded image, where they are
// contiguous: unk_04 stays big-endian there (read with Port_ReadBE16/32), and func_8220AA54 sets every enabled word
// natively before it is read.
#define D_8220DEF4 ((Fragment17ChoiceEntry *)Memmap_GetFragmentVaddr(0x8220DEF4))

typedef struct Fragment17TextureHeader {
    u16 width;
    u16 height;
    u8 format;
    u8 size;
    u8 unk_06[2];
} Fragment17TextureHeader;

typedef struct Fragment17TextureRecord {
    S1_unk_D_86002F58_004_000 model; // PORT: the model object itself (was u8[360], its N64 size)
    void *layout;
    Fragment17TextureHeader *texture;
    s16 tile_count;
    s16 tile_height;
} Fragment17TextureRecord;

typedef s32 (*Fragment17NodeCallback)(s32, void *);

typedef struct unk_func_8220AC64_pair { s16 unk_00; s16 unk_02; } unk_func_8220AC64_pair;

typedef struct Fragment17TransitionModelRecord {
    S1_unk_D_86002F58_004_000 model; // PORT: the model object itself (was u8[360], its N64 size)
    void *layout;
    void *unk_16C; // PORT: a texture (was u8[4]); the N64 names it D_82210844 and D_822109B4 for entries 0 and 1
} Fragment17TransitionModelRecord;

typedef struct {
    f32 unk00;
    f32 unk04;
    f32 unk08;
    f32 unk0C;
    f32 unk10;
    f32 unk14;
} Unk18;

typedef struct Fragment17SpriteSlot {
    f32 center_x;
    f32 center_y;
    f32 scale_x;
    f32 scale_y;
    u32 unk_10;
    u32 unk_14;
} Fragment17SpriteSlot;

typedef struct F17OverlayHeader {
    /* 0x00 */ s16 state;
    /* 0x02 */ s16 unk_02;
    /* 0x04 */ s16 x;
    /* 0x06 */ s16 y;
} F17OverlayHeader; // size = 0x8

// The star-glint burst that plays when the cursor flies into the chosen painting (func_8220B7A0 starts it,
// func_8220B478 draws it with texture file 0x93 entry 0, the six-pointed star glint). On the N64 this is the block at
// 0x822109C0 (D_822109C0 header, D_822109C8 alpha, D_822109CC/CF colours, D_822109D4 texture, D_822109D8 glints).
// PORT: one C-owned object (fragment17_11A7F0.c). The decomp's file-static header and the lifted symbols the draw code
// read were two copies, so the burst started in one and was never drawn from the other. Offsets are the N64's; the
// texture pointer lives in D_822109D4 (C-owned) instead of at 0x14.
typedef struct F17GlintBurst {
    /* 0x00 */ F17OverlayHeader header;
    /* 0x08 */ s16 alpha;
    /* 0x0A */ u8 unk_0A[2];
    /* 0x0C */ u8 color[3];
    /* 0x0F */ u8 color2[3];
    /* 0x12 */ u8 unk_12[6]; // 0x14 held the texture on the N64
    /* 0x18 */ Fragment17SpriteSlot glints[16];
} F17GlintBurst;

typedef struct F17State10C32 {
    s16 state;
    s16 unk_02;
    s16 unk_04;
} F17State10C32;

typedef struct Fragment17Slot {
    s16 state;
    s16 counter;
    s16 unk_04;
    s16 unk_06;
    void *resource; // PORT: a texture (was s32; func_8004C990)
    s16 unk_0C;
    s16 unk_0E;
    f32 unk_10;
    f32 unk_14;
} Fragment17Slot;

typedef struct Fragment17SlotPool {
    u32 unk_00;
    Fragment17Slot slots[8];
} Fragment17SlotPool; // PORT: D_82210B60 (fragment17_11B210.c sSlotPool)

typedef struct Fragment17SlotFrame {
    s16 resource_id;
    s16 unk_02;
    f32 unk_04;
    f32 unk_08;
} Fragment17SlotFrame;

typedef struct Fragment17Panel {
    s16 mode;
    s16 state;
    s16 counter;
    Vec2s pair_06;
    Vec2s pair_0A;
    Vec2s pair_0E;
    Vec2s pair_12;
} Fragment17Panel;

typedef struct Fragment17MenuPrefix {
    s16 enabled;
    s16 state;
    s16 counter;
    s16 selected_panel;
    s16 result;
    s16 selection;
    s16 secondary_selection;
} Fragment17MenuPrefix;

// The main menu's suspended-battle prompt (N64 0x82210C30, bss). Keeps the N64 offsets: func_8220C340 and
// func_8220D560 walk the panels as raw record + 0x14 + i * 0x16.
typedef struct Fragment17SuspendPrompt {
    /* 0x00 */ Fragment17MenuPrefix menu;
    /* 0x0E */ s16 pad_0E;
    /* 0x10 */ u8 pad_10[4]; // D_82210C40 on the N64; C-owned on its own (a host pointer)
    /* 0x14 */ Fragment17Panel panels[2];
} Fragment17SuspendPrompt; // 0x40

/* Function prototypes */
s32 func_82200020(s32 arg0, void *arg1);
s32 func_822000F0(s32 arg0, void *arg1);
s32 func_82200374(void);
s32 func_822003EC(u32 arg0, intptr_t arg1); // PORT: returns the choice
s32 func_82200600(u8 *arg0, u16 arg1);
s32 func_82200694(void *arg0);
void func_822006CC(F822006CC_Particle *arg0, s32 arg1, s32 arg2);
void func_822007D8(u8 *arg0);
void func_82200C3C(u8* arg0);
s32 func_82200C60(void);
void func_82200CB4(void);
s32 func_82200CEC(s32 a0);
void func_82200D8C(u8 *arg0, u8 arg1);
void func_822011AC(s32 arg0, s32 arg1, f32 arg2, s32 arg3, s32 arg4);
void func_82201460(Func82201460Record *arg0);
void func_822014FC(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
s32 func_82201518(u8 *arg0);
s32 func_8220158C(void *arg0);
s32 func_822015B4(void);
void func_822017B0(u8* arg0);
s32 func_82201834(s16 *arg0);
void func_82201960(u8 *arg0);
void func_82201AE0(u8 *arg0);
s32 func_82201C14(void);
void func_82201C70(F82201C70_State *arg0, F82201C70_Input *arg1);
s32 func_82201D08(void *arg0);
s32 func_82201D30(u8 *arg0);
s32 func_82202628(s32 arg0);
s32 func_8220268C(s32 arg0, s32 arg1);
s32 func_82202BE4(s32 arg0, F82201C70_Input *arg1);
void func_822037E4(void);
void func_82203A84(void);
s32 func_82203A98(void);
s32 func_82203B3C(void);
void func_82203B98(void);
void func_82203E40(void);
void func_8220402C(void);
void func_822040A0(s16 *arg0);
void func_82204148(void);
void func_82204444(void);
void func_82204488(s16 *arg0);
void func_82204744(void);
s32 func_82204780(s32 arg0, s32 arg1);
s32 func_822047BC(s32 arg0, s32 arg1);
void func_82204804(s32 arg0);
s32 Fragment17_OptionColorCallback(s32 mode, void *node);
s32 func_82205F2C(s32 arg0, u8 *arg1);
s32 func_82206124(s32 arg0, void *arg1);
s32 func_82206400(s32 arg0, void *arg1);
void func_822067C4(s32 arg0, void *arg1);
void func_82206804(s32 arg0, void *arg1); // PORT: a UI callback (the node was left in a1)
void Fragment17_InitFadeState(void);
s32 func_82206950(void);
s32 func_82206B64(s32 arg0);
s32 func_82206EB8(s32 mode, void *node);
s32 func_822072D0(s32 mode, void *node);
s32 func_82207414(s32 mode, void *node);
s32 func_822075D0(s32 mode, void *node);
void func_82208518(void);
s32 func_822085EC(void);
s32 func_82208678(void);
s32 func_822088FC(void);
s32 func_822089C0(void);
s32 func_82208A1C(s32 arg0);
void func_82208DCC(void);
s32 func_82208EB0(void *arg0);
void func_82209000(s32 arg0);
f32 func_822091E0(f32 arg0);
void func_822091F0(void);
void func_82209360(void);
void func_822094C4(void);
void func_8220980C(void);
void func_82209974(void);
void func_82209BA4(void);
void func_82209E90(void);
s32 func_82209EA8(void);
s32 func_82209F50(void *arg0);
s32 func_8220A098(void *arg0);
s32 func_8220A154(s32 arg0, void *arg1);
s32 func_8220A5BC(s32 arg0, s32 arg1);
s32 func_8220AA08(s32 arg0, s32 arg1);
s32 func_8220AC38(void);
s32 func_8220AC64(void);
void func_8220ACF4(void);
s32 func_8220AD04(void);
s32 func_8220AD10(void);
void func_8220AD1C(s16 *arg0);
s32 func_8220AE10(void);
void func_8220AE30(s16 *arg0);
void func_8220B770(void);
void func_8220B850(Fragment17Slot *slot);
void func_8220B900(void);
void func_8220B930(void);
s32 func_8220BC40(void);
void func_8220BD00(void *arg0, s32 mode);
void func_8220BD90(s16 *arg0);
void func_8220BDAC(void *arg0);
void func_8220BE84(s16 *arg0);
void func_8220BE94(void *arg0);
void func_8220C030(void *arg0);
void func_8220C08C(void *arg0);
void func_8220C1C4(void *arg0);
void func_8220C340(void);
void func_8220C42C(u8 *arg0, u8 *arg1, s16 *arg2);
void func_8220C470(Fragment17Panel *panel);
void func_8220CB34(s32 x, s32 y, s32 width, s32 height);
void func_8220CE10(Fragment17Panel *panel);
s32 func_8220D630(void);
s32 func_8220D670(void);
s32 func_8220D67C(void);
s32 func_8220D6AC(void);

#endif // _FRAGMENT17_H_
