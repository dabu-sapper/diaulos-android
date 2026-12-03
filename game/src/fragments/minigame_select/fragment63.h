#ifndef _FRAGMENT63_H_
#define _FRAGMENT63_H_

#include "global.h"
#include "color_adjustment.h"
#include "fragment64_shared.h"
#include "47580.h"
#include "4EE50.h"
#include "4F800.h"
#include "controller.h"

/* PORT: the select screen's view block (func_87E1144C; D_87E1BA20->unk_24C8), as a host struct: 0x93C bytes on the
 * N64, whose offsets are given. Its UI trees, model pool and geo root hold host pointers. */
typedef struct MinigameSelectTree {
    /* 0x00 */ struct UiNode *tree; // func_8004EB58
    /* 0x04 */ u8 alpha;            // faded by func_87E11534; drawn while nonzero (func_87E11A5C)
} MinigameSelectTree;               // 8 bytes on the N64

/* An idle animation (func_87E0FBB4 blinks, func_87E0FC90/func_87E0FDB4 sequences); 0x18 bytes, all words. */
typedef struct MinigameSelectIdle {
    /* 0x00 */ u32 sequenceTimer;
    /* 0x04 */ u32 blinkTimer;
    /* 0x08 */ u32 blinkFrame;
    /* 0x0C */ u32 sequence;      // index into a MinigameSelectSequence table
    /* 0x10 */ s32 sequenceFrame; // -1 when idle
    /* 0x14 */ u32 flags;         // bit 0 blinking, bit 1 playing a sequence
} MinigameSelectIdle;

typedef struct MinigameSelectSequence {
    /* 0x00 */ u32 *frames;
    /* 0x04 */ u32 count;
} MinigameSelectSequence; // 8 bytes on the N64 (D_87E1A870, D_87E1A988, D_87E1AA10)

typedef struct MinigameSelectStick {
    /* 0x00 */ u32 frames;
    /* 0x04 */ u32 state; // func_87E0F740
} MinigameSelectStick;

typedef struct MinigameSelectView {
    /* 0x000 */ u8 *text;      // message being typed out (func_87E0F188 / func_87E0F1C4)
    /* 0x004 */ u8 textActive; // bit 0
    /* 0x006 */ s16 textPos;
    /* 0x008 */ s32 unk_08;
    /* 0x00C */ s32 unk_0C;
    /* 0x010 */ s32 unk_10;
    /* 0x014 */ s32 unk_14;
    /* 0x018 */ s32 unk_18;
    /* 0x01C */ MinigameSelectTree unk_1C[2];
    /* 0x02C */ MinigameSelectTree unk_2C[50];
    /* 0x1BC */ MinigameSelectTree unk_1BC[4];
    /* 0x1DC */ MinigameSelectTree unk_1DC[1];
    /* 0x1E4 */ MinigameSelectIdle unk_1E4;
    /* 0x1FC */ MinigameSelectIdle unk_1FC;
    /* 0x214 */ MinigameSelectIdle unk_214;
    /* 0x22C */ struct FontItemGroup fontGroups[9]; // func_800476A0
    /* 0x2BC */ s32 errors;    // func_8004DCFC results, read by fragment63_303990.c
    /* 0x2C0 */ s32 frame;
    /* 0x2C4 */ u8 *session;   // read at N64 offsets (0x2182 ...)
    /* 0x2C8 */ F2684State pool;
    /* 0x2DC */ MinigameModelSlot slots[4];
    /* 0x90C */ void *modelData; // process_geo_layout, passed to func_8003F114
    /* 0x910 */ s32 unk_910;     // func_87F08DF8
    /* 0x914 */ MinigameSelectStick sticks[4];
    /* 0x934 */ void *geoRoot;
    /* 0x938 */ s8 cursor;
    /* 0x93A */ u16 unk_93A;     // func_80054668
} MinigameSelectView;
extern MinigameSelectView *D_87E1EBB8;



/* PORT: the select screen's four-card menu (func_87E02794; D_87E1BA20->unk_28, D_87E1EB50), as a host struct: 0x288
 * bytes on the N64, whose offsets are given. The choice goes to the session's byte 0x2180. */
typedef struct MinigameSelectCard {
    /* 0x00 */ s32 frame;
    /* 0x04 */ s32 kind;
    /* 0x08 */ Gfx *displayList; // func_87F08E7C
    /* 0x0C */ void *image;      // render target (func_800071A4)
    /* 0x10 */ u8 motion[0x88];  // func_87F0B1A4's interpolation record; its word at 0x84 is nonzero while moving
} MinigameSelectCard;           // 0x98 bytes on the N64

typedef struct MinigameSelectCardMenu {
    /* 0x000 */ s32 phase;
    /* 0x004 */ s32 selected;
    /* 0x008 */ F2684State pool;
    /* 0x01C */ MinigameSelectCard cards[4];
    /* 0x27C */ void *modelData;
    /* 0x280 */ u8 *session;
    /* 0x284 */ s8 column;
    /* 0x285 */ s8 row;
} MinigameSelectCardMenu;


/* PORT: the select screen's four-level menu (func_87E04ED4; D_87E1BA20->unk_4B8, D_87E1EB80), as a host struct:
 * 0x27C bytes on the N64, whose offsets are given. The choice goes to the session's byte 0x2181, in reverse order. */
typedef struct MinigameSelectLevelCard {
    /* 0x00 */ s32 index;
    /* 0x04 */ void *image;      // render target (func_800071A4), drawn by func_87E05258
    /* 0x08 */ Gfx *displayList; // func_87F08E7C
    /* 0x0C */ u8 motion[0x88];  // func_87F0B1A4's interpolation record; its word at 0x84 is nonzero while moving
} MinigameSelectLevelCard;      // 0x94 bytes on the N64

typedef struct MinigameSelectLevelMenu {
    /* 0x000 */ s32 phase;
    /* 0x004 */ s32 selected;
    /* 0x008 */ F2684State pool;
    /* 0x01C */ MinigameSelectLevelCard cards[4];
    /* 0x26C */ void *modelData; // process_geo_layout
    /* 0x270 */ u8 *session;
    /* 0x274 */ u16 unlocks[4];  // func_8005493C: the saved unlock flags; bit 2 of [0] opens the first level
} MinigameSelectLevelMenu;

/* PORT: the select screen's twelve-game picker (func_87E078DC; D_87E1BA20->unk_734, D_87E1EB90), as host structs:
 * 0x190 bytes on the N64, whose offsets are given. The choice goes to the session's byte 0x2183. */
typedef struct MinigameSelectGameCard {
    /* 0x00 */ u8 motion[0x88];  // func_87F0B1A4's interpolation record; its word at 0x84 is nonzero while moving
    /* 0x88 */ s32 unk_88;       // passed to func_87E067F0, which ignores it
    /* 0x8C */ Gfx *displayList; // func_87F08E7C
    /* 0x90 */ void *image;      // render target (func_800071A4), drawn by func_87E06808
    /* 0x94 */ f32 unk_94;
    /* 0x98 */ s8 index;
} MinigameSelectGameCard;       // 0x9C bytes on the N64

typedef struct MinigameSelectGamePokemon {
    /* 0x00 */ s32 game;         // the game whose Pokémon it shows (-1 none)
    /* 0x04 */ s32 which;        // 0 or 1: D_87E19F64[game][which]
    /* 0x08 */ u8 motion[0x88];
    /* 0x90 */ SceneLoadContext *icon; // PokeIcon_AllocLoadContext
} MinigameSelectGamePokemon;    // 0x94 bytes on the N64

/* One Pokémon pose of D_87E19F64 (ROM data, 0x44 bytes, no pointers). */
typedef struct MinigameSelectPokemonPose {
    /* 0x00 */ s32 species;
    /* 0x04 */ s32 animations[4];    // the first, then one at random each time it finishes
    /* 0x14 */ s32 chosenAnimation;  // once the game is confirmed
    /* 0x18 */ s32 eventTracks[4];   // paired with animations[]
    /* 0x28 */ s32 idleEventTrack;   // now and then (5%)
    /* 0x2C */ f32 scale;
    /* 0x30 */ Vec3s rotation;
    /* 0x38 */ Vec3f position;
} MinigameSelectPokemonPose;

typedef struct MinigameSelectGameCursor {
    /* 0x00 */ s32 kind;             // 0 the cursor, 1 its shadow
    /* 0x04 */ MinigameModelSlot *slot;
    /* 0x08 */ MinigameModelSlot *target; // the card the cursor sits on; the cursor, for the shadow
    /* 0x0C */ void *texture;        // func_8004C990
    /* 0x10 */ Gfx *displayList;
    /* 0x14 */ u8 motion[0x88];
} MinigameSelectGameCursor;     // 0x9C bytes on the N64

typedef struct MinigameSelectGameIcon {
    /* 0x0 */ void *texture;         // func_8004C990
    /* 0x4 */ u8 alpha;
} MinigameSelectGameIcon;       // 8 bytes on the N64

typedef struct MinigameSelectGameBanner {
    /* 0x00 */ Gfx *displayList;
    /* 0x04 */ void *image;          // render target, drawn by func_87E0664C
    /* 0x08 */ u8 motion[0x88];
    /* 0x90 */ MinigameSelectGameIcon icons[12];
} MinigameSelectGameBanner;

typedef struct MinigameSelectGameMenu {
    /* 0x000 */ u32 frame;
    /* 0x004 */ s32 phase;
    /* 0x008 */ s32 selected;
    /* 0x00C */ s32 target;          // the game the computer steps toward (func_87E07A2C)
    /* 0x010 */ u8 unk_10[8];
    /* 0x018 */ F2684State pool;        // the banner and the twelve cards
    /* 0x02C */ F2684State pokemonPool;
    /* 0x040 */ F2684State cursorPool;
    /* 0x054 */ MinigameModelSlot *cursorSlot;
    /* 0x058 */ MinigameSelectGameBanner banner;
    /* 0x148 */ u8 panel[8];         // SlotPanelBackground (fragment64.h): func_87F0BD30, drawn by func_87F0BD48
    /* 0x150 */ MinigameSelectGameCard *cards;        // 12
    /* 0x154 */ MinigameSelectGamePokemon *pokemon;   // 2
    /* 0x158 */ MinigameSelectGameCursor *cursors;    // 2
    /* 0x15C */ u8 unk_15C[4];
    /* 0x160 */ void *bannerModel;   // process_geo_layout
    /* 0x164 */ void *cardModel;
    /* 0x168 */ void *cursorModel;
    /* 0x16C */ u8 unk_16C[4];
    /* 0x170 */ u8 *session;
    /* 0x174 */ s32 mode;            // 0 a roulette picks the game, 1 a player (or the computer) chooses
    /* 0x178 */ s32 port;            // the choosing controller
    /* 0x17C */ u32 timer;
    /* 0x180 */ s32 steps;
    /* 0x184 */ s32 stepsNeeded;
    /* 0x188 */ u32 roulettePhase;
    /* 0x18C */ u8 flags;            // bit 7: confirmed
} MinigameSelectGameMenu;
extern MinigameSelectPokemonPose *D_87E19F64[][2]; // PORT: typed (was u8 *: the poses were read as big-endian bytes)

typedef struct unk_func_87E03470 {
    s32 unk_00;
    Gfx *unk_04; // PORT: a display list (func_87F08DF8; was s32)
    u8 *unk_08;
    f32 unk_0C;
    f32 unk_10;
} unk_func_87E03470; // 0x14 bytes on the N64

/* PORT: the select screen's player menu (func_87E03594; D_87E1BA20->unk_2B0, D_87E1EB78), as a host struct: 0x208
 * bytes on the N64, whose offsets are given. */
typedef struct MinigameSelectPortIcon {
    /* 0x0 */ Gfx *displayList;
    /* 0x4 */ void *texture; // func_87E03020: the inserted Game Boy cartridge's picture, or NULL
    /* 0x8 */ u8 port;
} MinigameSelectPortIcon;   // 0xC bytes on the N64

typedef struct MinigameSelectPlayerMenu {
    /* 0x000 */ s32 phase;
    /* 0x004 */ s32 selected;
    /* 0x008 */ F2684State cardPool;
    /* 0x01C */ MinigameSelectCard cards[2];
    /* 0x14C */ F2684State iconPool;
    /* 0x160 */ unk_func_87E03470 icons[4];
    /* 0x1B0 */ F2684State portPool;
    /* 0x1C4 */ MinigameSelectPortIcon ports[4];
    /* 0x1F4 */ void *geoRoot;    // drawn into the first card
    /* 0x1F8 */ void *cardModel;
    /* 0x1FC */ void *iconModel;
    /* 0x200 */ void *portModel;
    /* 0x204 */ u8 *session;
} MinigameSelectPlayerMenu;

/* PORT: the select screen's tracking model, which follows another model (func_87E13380; D_87E1BA20->unk_2E08, D_87E1EBD8), as a host struct:
 * 0x2EC bytes on the N64, whose offsets are given. */
typedef struct MinigameSelectTracker {
    /* 0x000 */ u32 flags;           // bit 0 shown, bit 1 moving, bit 2 animating
    /* 0x004 */ s32 variant;         // picks textures[] / displayLists[]
    /* 0x008 */ s32 unk_08;
    /* 0x00C */ MinigameModelSlot *target; // the model it follows (func_87E13558)
    /* 0x010 */ Vec3f offset;
    /* 0x01C */ Vec3f wobble;
    /* 0x028 */ void *geoRoot;
    /* 0x02C */ F2684State pool;
    /* 0x040 */ MinigameModelSlot slot;
    /* 0x1CC */ u8 motion[0x88];     // func_87F0B1A4's interpolation record (floats and words; its word at 0x84 is
                                     // nonzero while moving)
    /* 0x254 */ void *modelData;     // process_geo_layout
    /* 0x258 */ void *textures[2];
    /* 0x260 */ Gfx *displayLists[2];
    /* 0x268 */ u32 frame;
    /* 0x26C */ u8 projection[0x80]; // two float matrices (func_87C037C0)
} MinigameSelectTracker;
extern MinigameSelectTracker *D_87E1EBD8;

/* PORT: idle-animation sequence tables, typed so their frame pointers lift (were s32[] in variables.h) */
extern MinigameSelectSequence D_87E1A870[6];
extern MinigameSelectSequence D_87E1A988[3];
extern MinigameSelectSequence D_87E1AA10[6];
extern struct unk_func_800505AC D_87E1A5E4; // an image animation key list (4F800.h), lifted with its pointer


typedef struct unk_func_87E00D54_Record {
    /* 0x000 */ u8 unk_000[0x6B8];
    /* 0x6B8 */ u32 unk_6B8_31 : 1;
                u32 unk_6B8_30 : 1;
                u32 unk_6B8_00 : 30;
    /* 0x6BC */ u8 unk_6BC[4];
} unk_func_87E00D54_Record;

typedef struct {
    s32 x;
    s32 y;
    s32 z;
} Func87E01868Vec;

typedef struct { u8 pad_60[0x60]; u8 red; u8 green; u8 blue; } Func87E0375CColor;

typedef struct {
  s32 unk_0;
  s32 unk_4;
  s32 unk_8;
} unk_D_87E1973C;

typedef struct { u8 pad_00[0x2180]; u8 mode; } F1E24ObjB;

typedef struct { u8 pad_00[4]; s32 value; u8 pad_08[0x278]; F1E24ObjB *obj; s8 out_284; s8 out_285; } F1E24StateB;


typedef struct {
    u32 unk_00_31 : 1;
    u32 unk_00_30 : 1;
    u32 unk_00_29 : 30;
} unk_func_87E04048;

typedef struct unk_func_87E04400 {
    s32 unk_00;
    s32 unk_04;
    s32 unk_08;
} unk_func_87E04400;

typedef struct { s32 id; u8 pad[0x12]; u8 flags; u8 tail; } F98UnsignedRecord;

typedef struct {
    u8 high : 1;
    u8 second : 1;
    u8 third : 1;
    u8 low : 5;
} ResetRecordFlags;

typedef struct {
    u8 pad[0x16];
    u8 a : 2;
    u8 flag : 1;
    u8 rest : 5;
} F87E081A0Record;

typedef struct {
    u8 pad[0x14];
    u32 pad14: 16;
    u32 marked: 1;
    u32 tested: 1;
    u32 pad_rest: 14;
} F63_Record;

typedef struct {
    u8 pad[0x14];
    s16 unk14;
    u8 pad16[0x218C - 0x16];
    s8 value218C;
    s8 value218D;
    s8 value218E;
    u8 pad218F[0x2190 - 0x218F];
    F63_Record records[4];
} F63_OwnerData;

typedef struct {
    u8 pad[4];
    s32 state;
    s32 pad8;
    s32 mode;
    s32 submode;
    u8 pad14[0x20 - 0x14];
    F63_OwnerData *data;
    u8 pad24[0x60 - 0x24];
    u8 widget60[0x8C - 0x60];
    u8 widget8C[0x628 - 0x8C];
    u8 widget628[0x1998 - 0x628];
    s32 selection;
} F63_088E0_Owner;

typedef struct D6BCNode {
    u8 pad0[4];
    struct D6BCNode *next;
    u8 pad1[0x30];
    u8 *child;
    u8 pad2[0xC];
    f32 values[3];
} D6BCNode;

typedef struct { u8 unk_00[233]; s8 unk_E9; u8 unk_EA[2]; } SlotCycleEntry;

typedef u8 SlotCycleItem[396];

typedef struct {
    u8 unk_00[24];
    SlotCycleItem *unk_18;
    u8 unk_1C[12];
    SlotCycleEntry unk_28[4];
    u8 unk_3D8[28];
    s32 unk_3F4;
    u8 unk_3F8[4];
    s32 unk_3FC;
    s32 unk_400;
    s32 unk_404;
    s8 unk_408;
} SlotCycleState;

typedef struct {
    u8 pad[0x88];
    s32 *val;
    u8 pad2[0x60];
} Fragment63_SubStruct;

typedef struct unk_func_87E0E2C8_2190 {
    s32 unk_00;
    u8 unk_04[20];
} unk_func_87E0E2C8_2190;

typedef struct unk_func_87E0E2C8 {
    u8 unk_0000[8584];
    s32 unk_2188;
    u8 unk_218C[4];
    unk_func_87E0E2C8_2190 unk_2190[4];
} unk_func_87E0E2C8;

typedef struct { s32 count; u32 pad_04[4]; u32 pad14:16; s32 marked:1; u32 rest:15; } SlotRecord;

typedef struct TreeNode_80050428 TreeNode_80050428;

typedef struct unk_func_87E11E48_record {
    s32 unk_00;
    u8 unk_04[136];
    s32 unk_8C;
    u8 *unk_90;
    s32 unk_94;
} unk_func_87E11E48_record;

typedef struct unk_func_87E11E48_item {
    u8 unk_00[56];
    unk_func_87E11E48_record *unk_38;
    u8 unk_3C[336];
} unk_func_87E11E48_item;

typedef struct unk_func_87E13558 {
    f32 unk_00;
    f32 unk_04;
    f32 unk_08;
} unk_func_87E13558;

typedef struct { s16 unk_00[3]; } unk_func_87E12D80_rotation;

typedef struct Func87E13268_State {
    u8 pad0[0x254];
    s32 field254;
    s32 field258;
    s32 field25C;
    s32 field260;
    s32 field264;
} Func87E13268_State;

typedef struct {
    u8 pad_1d[0x1D];
    u8 alpha;
    u8 pad_3c[0x1E];
    u8 red;
    u8 green;
    u8 blue;
} Func87E13D18Context;

typedef struct {
    u8 *mon;
    ColorAdjustment adjustment;
} Fragment63MonSlot;

typedef struct { u16 unk_0, unk_2, unk_4; } Unk6;

typedef struct { u32 unk_0; u32 unk_4; u32 unk_8; } Unk12;

typedef struct { u8 pad0[0x20]; u8 *unk20; u8 pad24[0x14]; u8 *unk38; u8 pad3C[0x18C - 0x3C]; } Unk87E14FF4Elem;

typedef struct { s32 x[2]; } Unk87E14FF4D;

typedef struct { s32 id; u8 *owner; s32 unk8; s32 unkC; } Unk87E14FF4E;

typedef struct { u8 pad0[0x24]; u8 anim[0x1D]; u8 alpha; u8 pad42[0xA]; f32 height; u8 pad50[4]; f32 scale[3]; u8 pad60[0x64]; s32 opacity; } F15334StackChild;

typedef struct { u8 high : 1; u8 next : 1; u8 rest : 6; } F155E8I7Flags;

typedef struct { u32 color; u32 data; F155E8I7Flags flags; u8 pad[3]; } F155E8I7Record;

typedef struct { void *head; u8 pad[0x84]; F155E8I7Record records[1]; } F155E8I7Owner;

typedef struct { void *head; u8 pad[0x84]; u32 color; u32 data; F155E8I7Flags flags; u8 tail[3]; } F155E8I7Overlay;

typedef struct {
    u8 pad0[6];
    u16 buttonsHeld;
    u8 pad1[0x10];
    f32 stickXNorm;
    f32 stickYNorm;
    u8 pad2[8];
} CtrlTemp;

typedef struct {
    s8 used;
    u8 pad1[0x1F];
    u8 level;
    u8 pad21[0x17];
    s8 name[10];
    u8 pad42[0x1A];
} F87E1921C_Entry; /* size 0x5C */

typedef struct {
    u8 pad0[0x30];
    F87E1921C_Entry entries[18];
    u8 pad6A8[0x10];
    u32 active : 1;
    u32 rest : 31;
    u8 pad6BC[4];
} F87E1921C_Player; /* size 0x6C0 */

typedef struct {
    F87E1921C_Player *players;
    u32 enabled : 1;
    u32 rest : 31;
} F87E1921C_State;

/* Function prototypes */
void func_87E00020(void);
void func_87E00030(void);
void func_87E00044(void);
void func_87E0006C(void);
void func_87E000D4(void);
void func_87E00100(s32 arg0);
void func_87E00148(void);
void func_87E00184(void);
void func_87E001CC(void);
void func_87E00204(void);
void func_87E0027C(void);
void func_87E002E4(void);
void func_87E00320(s32 *arg0);
void func_87E00360(void);
void func_87E00394(void);
void func_87E00590(void);
void func_87E005C0(void);
void func_87E0072C(void);
void func_87E00BDC(s32 *arg0);
void func_87E00C70(s32 *arg0);
void func_87E00D54(void);
void func_87E00E04(s32 arg0);
void func_87E00ED4(s32 arg0);
void func_87E00F4C(s32 arg0);
void func_87E0101C(s32 *state);
void func_87E01128(u8 *arg0);// PORT: as defined in game/src/fragments/minigame_select/fragment63_303990.c
void func_87E0123C(s32 *arg0);
void func_87E013AC(void);
s32 func_87E01424(s32 arg0, u8 *arg1);
void func_87E015F4(Vec3f *arg0, s8 *arg1);
u8 * func_87E0167C(void);
MinigameInput *func_87E016C8(void);
void *func_87E01800(s32 arg0);
void func_87E01868(void);
void func_87E01A5C(s32 arg0, s32 arg1);
void func_87E01F04(MinigameSelectCardMenu *arg0);
void func_87E01EB0(MinigameSelectCardMenu *arg0);
s32 func_87E021CC(MinigameSelectCardMenu *arg0);
void func_87E01F44(MinigameSelectCardMenu *arg0);
void func_87E02150(s32 *arg0);
void func_87E02538(MinigameSelectCardMenu *arg0);
void func_87E0276C(MinigameSelectCardMenu *arg0);
void func_87E028D8(MinigameSelectPlayerMenu *arg0);
void func_87E02A28(void);
void func_87E02A70(MinigameSelectPlayerMenu *arg0);
void func_87E02B60(void);
void func_87E02F40(s32 arg0, s32 arg1);
void D_87E03018(void);
void func_87E03020(MinigameSelectPortIcon *arg0);
void func_87E030F0(s32 arg0, s32 arg1);
void func_87E031C0(MinigameSelectPlayerMenu *arg0);
void func_87E03470(MinigameSelectPlayerMenu *arg0);
void func_87E03518(MinigameSelectPlayerMenu *arg0);
void func_87E035E4(void);
void func_87E0375C(s32 arg0, s32 arg1);
void func_87E03850(MinigameSelectPlayerMenu *arg0);
void func_87E03A08(MinigameSelectPlayerMenu *arg0);
void func_87E03B70(MinigameSelectPlayerMenu *arg0);
void func_87E03CBC(MinigameSelectPlayerMenu *arg0);
s32 func_87E03D48(MinigameSelectPlayerMenu *arg0);
void func_87E03D80(MinigameSelectPlayerMenu *arg0);
void func_87E03E48(MinigameSelectPlayerMenu *arg0);
s32 func_87E03FF0(MinigameSelectPlayerMenu *arg0);
s32 func_87E04030(MinigameSelectPlayerMenu *arg0);
void func_87E04048(MinigameSelectPlayerMenu *arg0);
s32 func_87E04114(MinigameSelectPlayerMenu *arg0);
s32 func_87E043F0(MinigameSelectLevelMenu *arg0);
void func_87E04400(MinigameSelectLevelMenu *arg0);
void func_87E044B8(void);
void func_87E0469C(s32 arg0, s32 arg1);
void func_87E04790(MinigameSelectLevelMenu *arg0);
void func_87E049A4(MinigameSelectLevelMenu *arg0);
void func_87E04A14(MinigameSelectLevelMenu *arg0);
s32 func_87E04AC4(MinigameSelectLevelMenu *arg0);// PORT: as defined in game/src/fragments/minigame_select/fragment63_307D60.c
void func_87E04AFC(MinigameSelectLevelMenu *arg0);
void func_87E04D2C(MinigameSelectLevelMenu *arg0);
s32 func_87E04ED4(MinigameSelectLevelMenu *arg0);
void func_87E05128(void);
void func_87E05148(MinigameSelectLevelMenu *arg0);
void func_87E05258(MinigameSelectLevelMenu *arg0);
void func_87E053D0(MinigameSelectLevelMenu *arg0);
void func_87E04AA4(MinigameSelectLevelMenu *arg0);
void func_87E055B0(void);
void func_87E05874(s32 arg0, s32 arg1);
void func_87E059F4(s32 arg0, s32 arg1);
void func_87E05BF0(s32 arg0, s32 arg1);
void func_87E05CE4(SceneLoadContext *arg0, s32 arg1, u8 *arg2, s32 arg3, s32 arg4);
void func_87E06068(MinigameSelectGameMenu *arg0);
void func_87E06100(MinigameSelectGameMenu *arg0);
void func_87E06290(MinigameSelectGameMenu *arg0);
u32 func_87E067F0(s32 arg0, s32 arg1);
void func_87E06908(void);
void func_87E069A4(MinigameSelectGameMenu *arg0);
void func_87E06B18(MinigameSelectGameMenu *arg0);
void func_87E06B54(MinigameSelectGameMenu *arg0);
void func_87E06BCC(MinigameSelectGameMenu *arg0);
void func_87E06CB4(MinigameSelectGameMenu *arg0);
void func_87E06D84(MinigameSelectGameMenu *arg0);
s32 func_87E06E48(MinigameSelectGameMenu *arg0);
void func_87E07194(MinigameSelectGameMenu *arg0);
s32 func_87E07278(MinigameSelectGameMenu *arg0);
void func_87E07330(MinigameSelectGameMenu *arg0);
void func_87E0736C(MinigameSelectGameMenu *arg0);
u16 func_87E074BC(MinigameSelectGameMenu *arg0);
void func_87E076E0(MinigameSelectGameMenu *arg0);
s32 func_87E07A2C(MinigameSelectGameMenu *arg0);
void func_87E07BD0(void);
void func_87E07CD0(void);
s32 func_87E07E08(void *arg0);
void func_87E07F18(s32 arg0);
s32 func_87E07F4C(void *arg0);
void func_87E07F98(void *arg0);
s32 func_87E0808C(void *arg0);
void func_87E08168(void *arg0);
void func_87E081A0(void *arg0);
s32 func_87E0835C(void *arg0, s32 arg1);
s32 func_87E08564(s32 arg0);
void func_87E087B0(void *arg0);
void func_87E088E0(F63_088E0_Owner *p);
void func_87E08B90(s32 arg0);
void func_87E08CD8(u8 *arg0);// PORT: as defined in game/src/fragments/minigame_select/fragment63_30B540.c
void func_87E08D70(void *arg0);
void func_87E08EF0(void *arg0);
void func_87E094C0(void *arg0);
void func_87E09514(F63_088E0_Owner *arg0);
void func_87E09654(u8 *arg0);
s32 func_87E09BDC(void *arg0, s32 arg1);
void func_87E09C20(u8 *arg0);// PORT: as defined in game/src/fragments/minigame_select/fragment63_30B540.c
void func_87E09F20(u8 *arg0);
void func_87E0A1B8(s32 arg0);
void func_87E0A2D4(void *arg0);
void func_87E0A5BC(void *arg0);
s32 func_87E0A620(void *arg0);
void func_87E0A724(u8 *arg0);// PORT: as defined in game/src/fragments/minigame_select/fragment63_30B540.c
void func_87E0A8E0(s32 arg0);
void func_87E0AA00(void *arg0);
void func_87E0AA8C(void);
void func_87E0AAE4(s32 arg0, s32 arg1);
void func_87E0AB9C(void);
void func_87E0ABBC(u8 *arg0);
void func_87E0AC0C(u8 *arg0);
void func_87E0AC8C(u8 *arg0);
void func_87E0AE64(void *arg0);
void func_87E0AF44(void *arg0);
void func_87E0B2CC(void *arg0);
void func_87E0B700(void);
void func_87E0B73C(s32 arg0, s32 arg1);
void func_87E0B834(void *arg0);
void func_87E0B884(void *arg0);
void func_87E0B9F0(void *arg0);
void func_87E0BE48(void *arg0);
void func_87E0C390(void *arg0);
void func_87E0C3F8(void *arg0);
s32 func_87E0C664(s32 *arg0);
int ListSlots_FindSelectedRecord(void *context);
void func_87E0C93C(void);
void func_87E0C974(s32 arg0, s32 arg1);
void func_87E0CA2C(void *arg0, s32 arg1);
void func_87E0CB88(void);
void func_87E0CBC8(void *arg0);
void func_87E0CC18(void *arg0);
void func_87E0CDAC(void *arg0);
void func_87E0D0A0(u8 *arg0);
void func_87E0D18C(u8 *arg0);
void ListSlots_StartAlternatingAnimations(u8 *state);
void func_87E0D500(u8 *arg0);
void ListSlots_UpdateAlternatingAnimations(u8 *state);
void func_87E0D6BC(void *arg0);
void func_87E0D73C(u8 *arg0);
void func_87E0DA4C(void *arg0);
void ListSlots_UpdateEntryCycling(u8 *context);
s32 func_87E0DC78(u8 *arg0);
void ListSlots_UpdateTransferAnimation(void);
s32 func_87E0E110(void *arg0);
void func_87E0E2C8(void *arg0);
void func_87E0E32C(void);
void func_87E0E3EC(u8 *arg0);
s32 func_87E0E714(u8 *arg0);
s32 ListSlots_UpdateState(u8 *state);
void ListSlots_DrawPanel(void *context);
void func_87E0F170(void);
void func_87E0F33C(void);
void func_87E0F664(s32 arg0, s32 arg1);
void func_87E0FBB4(s32 arg0, u8 *arg1, u32 arg2, u32 arg3);
void func_87E0FC90(s32 arg0, u8 *arg1, MinigameSelectSequence *arg2, u32 arg3, u32 arg4);
void func_87E0FDB4(s32 arg0, u32 *arg1, MinigameSelectSequence *arg2, s32 arg3, u32 arg4);
void func_87E0FFA0(void *arg0, s32 arg1);
void func_87E10094(s32 arg0, void *arg1);
void func_87E10154(s32 arg0, void *arg1);
void func_87E10214(s32 arg0, void *arg1);
s32 func_87E102D4(s32 arg0, u8 *arg1);
void func_87E10500(s32 arg0, u8 *arg1);
void func_87E105FC(void *arg0, u8 arg1);
void func_87E10628(void);
void func_87E10670(void);
void func_87E1078C(void);
void func_87E1097C(MinigameSelectTree *arg0, s32 arg1);
void func_87E109FC(MinigameSelectTree *arg0, s32 arg1);
void func_87E10B30(void);
void func_87E10F74(struct FontItemGroup *arg0, s32 arg1);
void func_87E10FD0(struct FontItemGroup *arg0, s32 arg1);
void func_87E1102C(struct FontItemGroup *arg0, s32 arg1);
void func_87E11088(struct FontItemGroup *arg0, s32 arg1);
void func_87E110E4(struct FontItemGroup *arg0, s32 arg1);
void func_87E11148(struct FontItemGroup *arg0, s32 arg1);
void func_87E11248(MinigameSelectView *arg0);
void func_87E113C8(void);
void func_87E1142C(void);
void func_87E1144C(MinigameSelectView *arg0, u8 *arg1);// PORT: as defined in game/src/fragments/minigame_select/fragment63_312AE0.c
void func_87E1162C(s32 *arg0, s32 *arg1, s32 *arg2);
void func_87E119DC(void);
void func_87E11AB8(void);
void func_87E11CC0(void);
void func_87E11D00(s32 arg0, s32 arg1);
void func_87E11E18(s32 arg0, s32 arg1);
void func_87E12120(void);
void func_87E121AC(s32 arg0, s32 arg1);
void func_87E126B4(s32 arg0);
void func_87E127B8(void *arg0, s32 arg1, void **arg2, void **arg3);
s32 func_87E12D48(u8 *arg0);
void func_87E12D80(void);
void func_87E130F0(s32 arg0, s32 arg1);
void func_87E131D8(MinigameSelectTracker *arg0);
void func_87E13248(void);
void func_87E13268(MinigameSelectTracker *arg0);
void func_87E1331C(MinigameSelectTracker *arg0);
void func_87E13558(MinigameModelSlot *arg0, f32 arg1, f32 arg2, f32 arg3, s32 arg4);
void func_87E13480(s32 arg0);
void func_87E13380(MinigameSelectTracker *arg0);
void func_87E133F0(void);
void func_87E13458(void);
void func_87E134E8(void);
void func_87E13654(void);
void func_87E1366C(void);
s32 func_87E13688(void);
s32 func_87E1369C(void);
s32 func_87E136F0(s32 arg0, s32 arg1);
void func_87E1374C(void);
void func_87E13848(s32 arg0, s32 arg1);
void * func_87E13C94(u8 *arg0);
void func_87E13D18(s32 arg0, s32 arg1);
void func_87E13E04(void);
void func_87E14458(void);
void func_87E14480(u8 *resource, Fragment63MonSlot *slot, u8 *model, s32 arg3, s32 arg4);
void func_87E14898(void *arg0);
void func_87E14984(void *arg0);
void func_87E14A60(void);
void func_87E14BA8(void);
void func_87E14D24(void);
void func_87E14E08(u8 *arg0);
void func_87E15430(void *arg0);
void func_87E156A0(void *arg0);
void func_87E15874(f32 *arg0, f32 *arg1, f32 *arg2);
void func_87E15920(s32 arg0, s32 arg1);
void func_87E15920_padding(void);
void func_87E15A08(void *arg0);
void func_87E15A78(void *arg0);
void func_87E15AD0(f32 *arg0);
void func_87E16200(f32 *arg0, f32 *arg1, f32 *arg2);
void func_87E1643C(void *arg0, void *arg1, void *arg2, void *arg3);
void func_87E16488(void *arg0);
void func_87E16738(void *arg0);
void func_87E16894(void *arg0);
void func_87E16AA4(void *arg0);
void func_87E16B50(void *arg0);
void func_87E16DC0(void *a0);
void func_87E16FC4(void *arg0);
s32 func_87E172F0(f32 arg0, f32 arg1, s32 arg2);
s32 func_87E1733C(u8 *arg0);
s32 func_87E17484(void *arg0);
s32 func_87E176A0(s32 arg0, s32 arg1);
void func_87E176FC(s32 arg0, s32 arg1);
void func_87E176FC_padding(void);
void func_87E17928(u8 *arg0);
s32 func_87E17EA8(u8 *arg0);
s32 func_87E17EC8(u8 *arg0);
void func_87E17ED0(void *arg0);
void func_87E17F48(void);
void func_87E17F74(void *arg0, void *arg1);
void func_87E18034(u8 *arg0, s32 arg1);
s32 func_87E18054(u8 *arg0);
s32 func_87E18120(u8 *arg0);// PORT: as defined in game/src/fragments/minigame_select/fragment63_319010.c
void func_87E181B4(u8 *arg0, s32 arg1);
s32 func_87E182A8(u8 *arg0);
void func_87E18410(u8 *arg0);
void func_87E18504(void);
void func_87E18738(s32 arg0, s32 arg1);
void func_87E18828(u8 *arg0);
void func_87E18B0C(void *arg0);
void func_87E18D20(void *arg0);
s32 func_87E18F08(u8 *arg0);
void func_87E191B0(u8 *arg0, s32 arg1);
void func_87E191C4(void *arg0);
void func_87E1921C(F87E1921C_State *state);


void func_87E00648(s32 arg0);
void func_87E00A84(void);
void func_87E015C0(s32 arg0);
void func_87E01628(void);
s32 func_87E016D8(void *arg0);
void *func_87E01720(s32 arg0, s32 arg1, s32 arg2, s32 arg3, void *arg4);
void *func_87E01798(s32 arg0);
void *func_87E017CC(s32 arg0);
void *func_87E01834(s32 arg0);
void func_87E01B50(MinigameSelectCardMenu *arg0);
void func_87E01DB4(MinigameSelectCardMenu *arg0);
void func_87E01E24(MinigameSelectCardMenu *arg0);
s32 func_87E01F0C(MinigameSelectCardMenu *arg0);// PORT: as defined in game/src/fragments/minigame_select/fragment63_305090.c
void func_87E02438(void);
void func_87E02470(MinigameSelectCardMenu *arg0);
void func_87E02794(MinigameSelectCardMenu *arg0, u8 *arg1);
void func_87E027E0(MinigameSelectPlayerMenu *arg0);
void func_87E03448(MinigameSelectPlayerMenu *arg0);
void func_87E03594(MinigameSelectPlayerMenu *arg0, u8 *arg1);
void func_87E03D28(MinigameSelectPlayerMenu *arg0);
void func_87E03CEC(MinigameSelectPlayerMenu *arg0);
void func_87E0520C(MinigameSelectLevelMenu *arg0, u8 *arg1);
s32 func_87E05400(u32 arg0);
void func_87E05458(MinigameModelSlot *arg0);
void func_87E05944(void);
void func_87E05AB0(void);
void func_87E05D74(void);
void func_87E0664C(MinigameSelectGameMenu *arg0);
void func_87E06808(MinigameSelectGameMenu *arg0);
void func_87E06D8C(MinigameSelectGameMenu *arg0, u8 *arg1);
void func_87E06EC0(MinigameSelectGameMenu *arg0);
void func_87E079FC(MinigameSelectGameMenu *arg0);
void func_87E07B74(MinigameSelectGameMenu *arg0);
s32 func_87E078DC(MinigameSelectGameMenu *arg0);
void func_87E07040(u8 *arg0, MinigameModelSlot *arg1, s32 arg2);
void func_87E072FC(MinigameSelectGameMenu *a, u16 b);
void func_87E07AC4(MinigameSelectGameMenu *arg0, s32 arg1);
void func_87E07C20(s32 arg0);
void func_87E07C90(void);
void func_87E07CB0(void);
s32 func_87E07DD0(u8 *arg0);// PORT: as defined in game/src/fragments/minigame_select/fragment63_30B540.c
s32 func_87E07ED8(u8 *arg0);// PORT: as defined in game/src/fragments/minigame_select/fragment63_30B540.c
void func_87E080F8(u8 *arg0);// PORT: as defined in game/src/fragments/minigame_select/fragment63_30B540.c
void func_87E082E4(void *arg0, s32 arg1);
void func_87E085CC(u8 *arg0, s32 arg1);
void func_87E08810(s32 arg0);
void func_87E08844(u8 *arg0, s32 arg1);// PORT: as defined in game/src/fragments/minigame_select/fragment63_30B540.c
void func_87E08B14(u8 *arg0);// PORT: as defined in game/src/fragments/minigame_select/fragment63_30B540.c
s32 func_87E08E8C(u8 *state, s32 port, u32 threshold);
void func_87E0A7A0(s32 arg0);
void func_87E0A7C8(s32 arg0);
void func_87E0A800(s32 arg0);
void func_87E0A838(s32 arg0);
void func_87E0A870(s32 arg0);
void func_87E0A8A8(s32 arg0);
void func_87E0AC6C(s32 arg0);
void func_87E0ADA8(u8 *arg0, s32 arg1, s32 *arg2, s32 arg3, s32 arg4);
void func_87E0B6D4(s32 arg0);
void func_87E0B7F4(void);
void func_87E0BE28(s32 arg0);
s32 func_87E0BE78(void *arg0);
void func_87E0BEB4(); // PORT: was "(arg0)", a K&R parameter list only IDO accepts in a declaration
void func_87E0BFFC(u8 *arg0, s32 sel, s32 mode);// PORT: as defined in game/src/fragments/minigame_select/fragment63_30F070.c
void func_87E0C290(u8 *arg0, s32 selected);
void WidgetTree_RunMessagePanelSilent_fragment63(s32 arg0, s32 arg1);
void func_87E0C608(u8 *arg0, s32 arg1);
void func_87E0C6CC(void *arg0);
void func_87E0C8DC(s32 arg0);
void func_87E0CD84(s32 arg0);
void ListSlots_ResetEntryState(void *arg0, s32 arg1);
void func_87E0D41C(u8 *arg0);
void func_87E0DE34(void *arg0);
s32 func_87E0E850(void *arg0);
void func_87E0F124(s32 arg0);
void func_87E0F188(u8 *arg0);
s32 func_87E0F1C4(void);
void func_87E0F288(MinigameModelSlot *arg0, s32 arg1);
void func_87E0F740(u8 *arg0, s32 arg1);
void func_87E0F74C(s32 arg0, void *arg1);
s32 func_87E10598(s32 arg0, void *arg1);
void func_87E1087C(MinigameSelectTree *arg0, s32 arg1);
void func_87E10F50(s32 arg0);
s32 func_87E11534(s32 count, s32 selected, MinigameSelectTree *entry, u8 inc, u8 dec);
void func_87E11850(s32 arg0);
void func_87E11924(s32 arg0);
void func_87E11A5C(s32 arg0, MinigameSelectTree *arg1);// PORT: as defined in game/src/fragments/minigame_select/fragment63_312AE0.c
void func_87E11B30(s32 arg0);
void func_87E11BA4(s32 arg0);
void func_87E11C38(s32 arg0);
void * func_87E12070(void *arg0, s32 arg1, s32 arg2);
void func_87E123B8(u8 *arg0);// PORT: as defined in game/src/fragments/minigame_select/fragment63_315A90.c
void func_87E12568(s32 arg0);
void func_87E12674(u8 *arg0, s32 arg1);// PORT: as defined in game/src/fragments/minigame_select/fragment63_315A90.c
void func_87E126D4(u8 *arg0, void *arg1, s32 arg2, s32 arg3, s32 arg4);// PORT: as defined in game/src/fragments/minigame_select/fragment63_315A90.c
void func_87E12B34(u8 *arg0);// PORT: as defined in game/src/fragments/minigame_select/fragment63_315A90.c
void func_87E12C1C(s32 arg0);
void func_87E12C50(s32 arg0);
void func_87E12C84(s32 arg0);
void func_87E12CB8(s32 arg0);
void func_87E12D28(s32 arg0);
void func_87E13924(void *arg0, u8 *arg1);// PORT: as defined in game/src/fragments/minigame_select/fragment63_317060.c
void func_87E13F84(u8 *arg0, s32 arg1);// PORT: as defined in game/src/fragments/minigame_select/fragment63_317060.c
void func_87E1425C(u8 *arg0);// PORT: as defined in game/src/fragments/minigame_select/fragment63_317060.c
s32 func_87E14578(u8 *arg0, s32 *arg1, s32 *arg2);
s32 func_87E146DC(void *arg0, u8 *arg1, s32 arg2);// PORT: as defined in game/src/fragments/minigame_select/fragment63_317060.c
void func_87E14F98(u8 *arg0);// PORT: as defined in game/src/fragments/minigame_select/fragment63_317060.c
void func_87E154E4(s32 arg0);
void func_87E15E18(f32 *arg0, f32 *arg1, s32 *arg2, s32 arg3);
void func_87E1614C(f32 *arg0, f32 *arg1, s32 *arg2, s32 arg3, s32 *arg4, s32 arg5);
void func_87E177E0(void);
void func_87E17DAC(u8 *arg0, s32 arg1);
void func_87E17F14(s32 arg0);
s32 func_87E181D0(u8 *arg0);
s32 func_87E18ECC(void *arg0);
void func_87E1918C(s32 arg0);


extern S1_GraphNode D_87E1EBC0; // PORT: a graph container node (GeoNode_CreateContainer), host-sized

/* Accessed through D_87E1EC88 in fragment minigame_select; fields are the offsets those accesses use. */
typedef struct unk_D_87E1EC88 {
    /* 0x00 */ s8 unk_00;
    /* 0x01 */ u8 unk_01;
    /* 0x02 */ s8 unk_02;
    /* 0x03 */ u8 unk_03;
    /* 0x04 */ s32 unk_04;
    /* 0x08 */ void *unk_08;
    /* 0x0C */ void *unk_0C;
    /* 0x10 */ char unk_10[0x1AD];
    /* 0x1BD */ u8 unk_1BD;
} unk_D_87E1EC88;
extern u8 *D_87E1EC88; // PORT: untyped (was unk_D_87E1EC88 *): the block is allocated and read at N64 offsets

/* The Mini-Game Park select screen's state (D_87E1BA28, pointed to by D_87E1BA20; 0x3128 bytes on the N64).
 * PORT: a host struct, C-owned (fragment63_303990.c). The sub-screens' blocks (func_87E02794's at 0x28, ...) keep
 * their N64 byte layout until they are typed. */

typedef struct unk_D_87E1BA20 {
    /* 0x0000 */ u8 *session;        // the Mini-Game Park session record (fragment63_main's arg1; read at N64 offsets)
    /* 0x0004 */ void *images[3];    // background images (func_8004D690(18)), by background mode
    /* 0x0010 */ s32 bgMode;
    /* 0x0014 */ s32 prevBgMode;
    /* 0x0018 */ u32 bgFade;         // 0..9
    /* 0x001C */ s32 result;         // fragment63_main's return value
    /* 0x0020 */ void *geoRoot;      // process_geo_layout(D_87E19670)
    /* 0x0024 */ s32 phase;          // which sub-screen runs (func_87E00A84)
    /* 0x0028 */ MinigameSelectCardMenu unk_28;   // func_87E02794 (top menu)
    /* 0x02B0 */ MinigameSelectPlayerMenu unk_2B0;  // func_87E03594
    /* 0x04B8 */ MinigameSelectLevelMenu unk_4B8;  // func_87E0520C
    /* 0x0734 */ MinigameSelectGameMenu unk_734;  // func_87E06D8C
    /* 0x08C4 */ u8 unk_8C4[0x199C]; // func_87E08BEC
    /* 0x2260 */ u8 unk_2260[0x268]; // func_87E17F74
    /* 0x24C8 */ MinigameSelectView unk_24C8; // func_87E1144C (D_87E1EBB8)
    /* 0x2E04 */ s32 unk_2E04;
    /* 0x2E08 */ MinigameSelectTracker unk_2E08; // func_87E13380
    /* 0x30F4 */ u8 unk_30F4[0x14];  // func_87F0DBE0
    /* 0x3108 */ MinigameInput unk_3108;   // func_87F0E390
    /* 0x3114 */ s32 unk_3114;
    /* 0x3118 */ u8 unk_3118[0x10];
} unk_D_87E1BA20;
extern unk_D_87E1BA20 *D_87E1BA20; // PORT: typed (was u8 *: the block was read at N64 offsets)

extern MinigameSelectPlayerMenu *D_87E1EB78; // PORT: typed (was u8 *, read at N64 offsets)

extern MinigameSelectLevelMenu *D_87E1EB80; // PORT: typed (was unk_D_87E1EB80, its N64 offsets)

extern MinigameSelectCardMenu *D_87E1EB50; // PORT: typed (was unk_D_87E1EB50, its N64 offsets)


extern MinigameSelectGameMenu *D_87E1EB90; // PORT: typed (was u8 *, read at N64 offsets)

#endif // _FRAGMENT63_H_
