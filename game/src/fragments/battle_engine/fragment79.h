#ifndef _FRAGMENT79_H_
#define _FRAGMENT79_H_

#include "global.h"
#include "geo.h"
#include "color_adjustment.h"
#include "geo_camera.h" // PORT: the geo camera / graph node types

struct SceneLoadContext;

// The battle scene's Pokémon (D_84191200[2], D_84191208 = 1P's, D_8419120C = 2P's; main_pool_alloc(0x7F8) each on
// the N64): Stadium 2's version of Stadium 1's ActivePokemon (Stadion battle_engine.h), whose names it takes for the
// shared parts. Stadium 2's battle state lives in the GB-style engine (D_84195208 / D_841951F8 / D_84195200), so
// there is no ActivePokemonState, thumbnail or caption here. Offsets in comments are N64 ones
// (tools/n64_layout.py ActivePokemon game/src/fragments/battle_engine/fragment79.h).
typedef struct PokemonAfterimage {
    /* 0x000 */ S1_unk_D_86002F58_004_000 displayObject;
    /* 0x168 */ char unk168[0x1];
    /* 0x169 */ u8 minimized;
    /* 0x16A */ s16 unk_16A;
    /* 0x16C */ s16 unk_16C;
    /* 0x16E */ char unk16E[0x2];
} PokemonAfterimage; // N64 size = 0x170

struct ActivePokemon;
typedef void (*ActivePokemonCallback)(struct ActivePokemon *);
// D_84183D54: 36 sets of the 7 per-frame steps an ActivePokemon runs (func_841125F4 copies one into callbacks)
typedef struct ActivePokemonCallbackSet {
    /* 0x00 */ ActivePokemonCallback steps[7];
} ActivePokemonCallbackSet; // N64 size = 0x1C

typedef struct ActivePokemon {
    /* 0x000 */ S1_unk_D_86002F58_004_000 displayObject;
    /* 0x168 */ char unk168[0x16C];
    /* 0x2D4 */ u8 *animationRecords;
    /* 0x2D8 */ PokemonAfterimage afterimages[2];
    /* 0x5B8 */ char unk5B8[0x4];
    /* 0x5BC */ Func80041FA0State unk_5BC;
    /* 0x5C0 */ struct SceneLoadContext *unk_5C0;
    /* 0x5C4 */ char unk5C4[0x4];
    /* 0x5C8 */ ActivePokemonCallback callbacks[7];
    /* 0x5E4 */ Vec3f unk_5E4;
    /* 0x5F0 */ Vec3f unk_5F0;
    /* 0x5FC */ s16 unk_5FC;
    /* 0x5FE */ s16 unk_5FE;
    /* 0x600 */ s16 unk_600;
    /* 0x602 */ s16 unk_602;
    /* 0x604 */ s16 unk_604;
    /* 0x606 */ s16 unk_606;
    /* 0x608 */ f32 launchSpeed;
    /* 0x60C */ f32 unk_60C;
    /* 0x610 */ f32 swayDamping;
    /* 0x614 */ char unk614[0x2];
    /* 0x616 */ s8 unk_616;
    /* 0x617 */ s8 unk_617;
    /* 0x618 */ u8 unk_618; // the move being shown
    /* 0x619 */ s8 unk_619;
    /* 0x61A */ u8 unk_61A;
    /* 0x61B */ u8 unk_61B;
    /* 0x61C */ u8 unk_61C;
    /* 0x61D */ u8 unk_61D;
    /* 0x61E */ char unk61E[0x1];
    /* 0x61F */ u8 unk_61F;
    /* 0x620 */ u8 unk_620;
    /* 0x621 */ char unk621[0x2];
    /* 0x623 */ s8 unk_623;
    /* 0x624 */ s8 unk_624;
    /* 0x625 */ char unk625[0x3];
    /* 0x628 */ s16 unk_628;
    /* 0x62A */ s16 unk_62A;
    /* 0x62C */ s16 unk_62C;
    /* 0x62E */ char unk62E[0x6];
    /* 0x634 */ f32 unk_634;
    /* 0x638 */ f32 unk_638;
    /* 0x63C */ f32 unk_63C;
    /* 0x640 */ f32 unk_640;
    /* 0x644 */ f32 unk_644;
    /* 0x648 */ f32 unk_648;
    /* 0x64C */ f32 unk_64C;
    /* 0x650 */ f32 unk_650;
    /* 0x654 */ f32 unk_654;
    /* 0x658 */ s16 unk_658;
    /* 0x65A */ char unk65A[0x2];
    /* 0x65C */ u16 unk_65C;
    /* 0x65E */ char unk65E[0x3];
    /* 0x661 */ u8 unk_661;
    /* 0x662 */ char unk662[0x2];
    /* 0x664 */ u8 *unk_664; // func_84113004
    /* 0x668 */ u8 *unk_668; // func_8411300C
    /* 0x66C */ u8 *unk_66C;
    /* 0x670 */ u8 *teamRoster;
    /* 0x674 */ u8 *unk_674;
    /* 0x678 */ u8 *unk_678; // func_84112FFC
    /* 0x67C */ u8 *unk_67C;
    /* 0x680 */ S1_unk_D_86002F58_004_000 pokeBall;
    /* 0x7E8 */ s16 unk_7E8;
    /* 0x7EA */ s16 unk_7EA;
    /* 0x7EC */ u16 unk_7EC;
    /* 0x7EE */ char unk7EE[0x6];
    /* 0x7F4 */ u16 unk_7F4;
    /* 0x7F6 */ s8 unk_7F6;
    /* 0x7F7 */ char unk7F7[0x1];
} ActivePokemon; // N64 size = 0x7F8

extern ActivePokemon *D_84191200[2]; // allocated by BattleAnim_AllocateSideObjects
extern ActivePokemon *D_84191208;    // = D_84191200[0], 1P's
extern ActivePokemon *D_8419120C;    // = D_84191200[1], 2P's
extern ActivePokemon *D_84190194;    // the effect's owner (func_8410890C / func_8410874C)
extern ActivePokemon *D_84190198;    // the shown move's user (func_841086F0)
extern ActivePokemon *D_8419019C;    // the shown move's target
extern ActivePokemonCallback D_84183D50;      // a step that does nothing (a finished step is set to it)
extern ActivePokemonCallbackSet D_84183D54[36];

typedef struct Func8410056CParticleS8 {
    u8 pad[0x98];
    s8 active;
    u8 tail[3];
} Func8410056CParticleS8;

typedef struct {
    u8 pad_00[1];
    u8 mode;
    u8 divisor;
    u8 count;
    s16 *values;
} Func84100688Table;

typedef struct {
    Func84100688Table *table;
    u8 *frames;
} Anim84100B3C;

typedef struct unk_func_841027B4 {
    /* 0x00 */ u8 unk_00[0x18];
    /* 0x18 */ f32 unk_18;
    /* 0x1C */ f32 unk_1C;
    /* 0x20 */ Vec3f unk_20;
    /* 0x2C */ Vec3f unk_2C;
    /* 0x38 */ Vec3f unk_38;
    /* 0x44 */ Vec3f unk_44;
    /* 0x50 */ Vec3f unk_50;
} unk_func_841027B4;

typedef struct unk_D_84190074 {
    /* 0x0000 */ MtxF unk_0000[0x16D];
} unk_D_84190074;

typedef struct {
    u16 x;
    u16 y;
    u16 z;
} ParticleEulerRange;

typedef struct {
    u16 x;
    u16 y;
    u16 width;
} RectJitterRange;

typedef struct { void (*callback)(void); s32 size; } ScriptCommand;

typedef struct unk_D_841833E0 {
    /* 0x00 */ u8 unk_00[8];
    /* 0x08 */ u8 r;
    /* 0x09 */ u8 g;
    /* 0x0A */ u8 b;
    /* 0x0B */ u8 unk_0B;
} unk_D_841833E0; // size = 0xC

typedef struct unk_D_84190218 {
    /* 0x00 */ Color_RGBA8 tints[2];
    /* 0x08 */ u8 r;
    /* 0x09 */ u8 g;
    /* 0x0A */ u8 b;
} unk_D_84190218;

typedef struct unk_D_841844D0 {
    s16 unk0;
    s16 unk2;
    f32 unk4;
    s16 unk8;
    s16 unkA;
    f32 unkC;
    f32 unk10;
    f32 unk14;
    f32 unk18;
} unk_D_841844D0;

// One of a camera controller's seven per-frame steps: update(camera, context), context being the side's actor
typedef void (*BattleCameraStep)(S1_unk_D_86002F34_00C *camera, ActivePokemon *context);
typedef struct BattleCameraStage {
    /* 0x00 */ ActivePokemon *context;
    /* 0x04 */ BattleCameraStep update;
} BattleCameraStage; // N64 size = 0x8

// D_8418414C: 32 sets of seven steps (func_84111348 / func_841113F8 copy one into a controller)
typedef struct BattleCameraStepSet {
    /* 0x00 */ BattleCameraStep steps[7];
} BattleCameraStepSet; // N64 size = 0x1C

// D_841911E0 / D_841911E4: each side's camera controller (main_pool_alloc(0xA4) in func_8410B27C);
// D_841911E8 is the one being updated (func_8410B330 finds it by camera). Offsets in comments are N64 ones.
typedef struct BattleCameraController {
    /* 0x00 */ S1_unk_D_86002F34_00C *camera; // PORT: a geo camera node (was u8 *); func_8410B27C's arg0 / arg1
    /* 0x04 */ BattleCameraStage stages[7]; // run by BattleAnim_RunCameraStageCallbacks
    /* 0x3C */ s16 unk_3C;
    /* 0x3E */ s16 unk_3E;
    /* 0x40 */ f32 unk_40;
    /* 0x44 */ f32 unk_44;
    /* 0x48 */ f32 unk_48;
    /* 0x4C */ f32 unk_4C;
    /* 0x50 */ f32 unk_50;
    /* 0x54 */ f32 unk_54;
    /* 0x58 */ f32 unk_58;
    /* 0x5C */ f32 unk_5C;
    /* 0x60 */ f32 unk_60;
    /* 0x64 */ f32 unk_64;
    /* 0x68 */ f32 unk_68;
    /* 0x6C */ f32 unk_6C;
    /* 0x70 */ f32 unk_70;
    /* 0x74 */ f32 unk_74;
    /* 0x78 */ f32 unk_78;
    /* 0x7C */ f32 unk_7C;
    /* 0x80 */ f32 unk_80;
    /* 0x84 */ f32 unk_84;
    /* 0x88 */ f32 unk_88;
    /* 0x8C */ f32 unk_8C;
    /* 0x90 */ s16 unk_90;
    /* 0x92 */ s16 unk_92;
    /* 0x94 */ s16 unk_94;
    /* 0x96 */ s16 unk_96;
    /* 0x98 */ s16 unk_98;
    /* 0x9A */ s16 unk_9A;
    /* 0x9C */ s16 unk_9C;
    /* 0x9E */ s16 unk_9E;
    /* 0xA0 */ s16 unk_A0;
    /* 0xA2 */ s16 unk_A2;
} BattleCameraController; // N64 size = 0xA4

extern BattleCameraController *D_841911E0; // 1P's
extern BattleCameraController *D_841911E4; // 2P's
extern BattleCameraController *D_841911E8; // the one being updated
extern BattleCameraStep D_84184148;        // a step that does nothing (a finished step is set to it)
extern BattleCameraStepSet D_8418414C[32];

// Battle scene objects set up by func_8410AA18 (PORT: were s32/u32 globals)
extern GfxImage *D_84190414, *D_84190418;          // 32x32 images (func_800071A4), one per side
// PORT: the battle's geo cameras, typed (were u8 arrays at their N64 size, which the host camera outgrows):
// D_84190428 / D_841910E0 the two side views, D_84190230 / D_84190320 the 32x32 portrait views.
// D_84190429 / D_841910E1 (their flag byte) and D_841904D0 / D_841904DC (D_84190428's eye / at) are fields.
extern S1_unk_D_86002F34_00C D_84190428, D_841910E0, D_84190230, D_84190320;
// PORT: one declaration for the camera math (the files declared these locally with u8 * / s32 arguments;
// an s32 distance converted the float, where on the N64 the bits passed through a GPR unchanged)
void Camera_ComputeEyeFromAngles(S1_Vec3f *from, S1_Vec3f *to, f32 dist, s16 pitch, s16 yaw); // PORT: as defined in src/36300.c
void func_80037120(Vec3f *arg0, Vec3f *arg1, f32 *arg2, s16 *arg3, s16 *arg4);

// A model rendered into a portrait view: a display object followed by the camera it is drawn with
// (main_pool_alloc(0x19C) in func_8411F598; the camera is the word at N64 offset 0x168).
typedef struct BattlePortraitModel {
    /* 0x000 */ S1_unk_D_86002F58_004_000 model;
    /* 0x168 */ S1_unk_D_86002F34_00C *camera;
    /* 0x16C */ u8 unk_16C[0x30];
} BattlePortraitModel; // N64 size 0x19C
extern BattlePortraitModel *D_84193F80[2];
extern BattlePortraitModel *D_84193F88, *D_84193F8C;

// D_8418D2A0: the 32 dynamic effect shapes (func_841047AC claims one by its inUse word, N64 stride 0x16C).
typedef struct BattleEffectShape {
    /* 0x000 */ S1_unk_D_86002F58_004_000 shape;
    /* 0x168 */ s32 inUse;
} BattleEffectShape; // N64 size 0x16C
extern BattleEffectShape D_8418D2A0[32];
extern f32 D_84190020[3]; // a position read by func_84104B5C (follows D_8418D2A0 on the N64)
extern S1_GraphNode D_84190030; // the effect shapes' container node
// PORT: the battle's per-side pointers, declared once (the files declared them locally as void * / u8 * / s32,
// and reached the other side's pointer at a 4-byte stride from the second one; on the host each is an array of
// two 8-byte pointers and those reads index [1 - side]). Set in Battle_InitState: D_841951F0 the battle block,
// D_841951F8 each side's team, D_84195200 its active party row, D_84195208 its battle state (team + 1080).
extern u8 *D_841951F0;
extern u8 *D_841951F8[2], *D_84195200[2], *D_84195208[2];
#define D_841951FC (D_841951F8[1]) // PORT: the decomp's name for D_841951F8[1]
#define D_84195204 (D_84195200[1]) // PORT: the decomp's name for D_84195200[1]
#define D_8419520C (D_84195208[1]) // PORT: the decomp's name for D_84195208[1]
// PORT: the background-load request's id list and its output table of loaded resource tables (16 entries on
// the N64; the table holds host pointers, so it is typed to get its own host-sized storage).
extern s16 D_8418D240[16];
extern void *D_8418D260[16];
extern SceneBackgroundRequest D_84193DD8;
// PORT: the move-effect tables, typed so the lifter converts them (were u8 arrays read at N64 strides, and
// D_84182A60 a two-pointer row whose second word is D_84182A5C's next effect pair). D_84182A5C has one record
// per animation: two effect words and the resource-id list (0x83-terminated bytes, func_841035DC). An effect
// word with 0x8000 set names a list (D_84182A30), with 0x4000 set a pair in D_84182A18, else a pair in
// D_84172A18; the decomp reached the first two through D_84162A30 / D_84172A18 at the flag's offset
// (D_84182A18 and D_84182A30 have no label in the decomp: the port names them, see gen_lift.py).
typedef struct BattleMoveEffect {
    /* 0x00 */ u16 effects[2];
    /* 0x04 */ u8 *resources;
} BattleMoveEffect; // N64 size 8
extern BattleMoveEffect D_84182A5C[304]; // PORT: 0x84182A5C-0x841833E0
extern u16 D_84172A18[6][2];
extern u16 D_84182A18[6][2];
extern u16 *D_84182A30[11]; // PORT: typed (was u8[]); D_84193DDC, its flags byte, is .flags
extern void *D_8419041C, *D_84190420;              // geo layouts (process_geo_layout of D_84183878 / D_841838D4)
extern struct SceneLoadContext *D_84190518;       // the special model (0xFC) context
extern struct SceneLoadContext *D_8419051C;
extern u8 *D_841910DC;                             // BinArchive_Open(func_800356CC(0))

// Per-effect callbacks: func_8410922C(n) runs D_84183700[n](n) and queues D_84183778[n] (polled until it returns
// nonzero, func_841092B8) and D_841837F0[n] (run every frame, func_8410933C) in the next of 8 slots.
// PORT: function pointer tables (were s32), so the lifter maps them to host functions.
typedef void (*BattleEffectStart)(s32 id);
typedef s32 (*BattleEffectPoll)(void);
typedef void (*BattleEffectStep)(void);
extern BattleEffectStart D_84183700[];
extern BattleEffectPoll D_84183778[];
extern BattleEffectStep D_841837F0[];
extern BattleEffectPoll D_841901C0[8];
extern BattleEffectStep D_841901E0[8];

typedef struct {
    s16 unk_00;
    s16 unk_02;
    f32 unk_04;
    s16 unk_08;
    s16 unk_0A;
    f32 unk_0C;
} unk_func_84113658;

typedef struct {
    s32 unk00;
    s16 unk04;
    s16 unk06;
    s16 unk08;
    s16 unk0A;
} UnkStruct8411F340;

typedef struct unk_D_84193DD0_entry {
    /* 0x00 */ u16 unk_00;
    /* 0x02 */ u16 unk_02;
    /* 0x04 */ u8 unk_04[12];
} unk_D_84193DD0_entry; // size = 0x10

typedef struct ActorOscillationStep {
    s16 unk_00;
    s16 unk_02;
    s16 unk_04;
} ActorOscillationStep;

typedef struct AfterimageRotation { s16 v[3]; } AfterimageRotation;

typedef struct {
    f32 v[4];
} BA_Vec4;

typedef struct AccuracyStageRatio {
    u8 numerator;
    u8 denominator;
} AccuracyStageRatio;

typedef struct { u32 words[16]; unsigned int :4; unsigned int fixed_damage:1; unsigned int :27; } SpecialDamageBits;

struct BattleHeaderDisplayView {
    u8 unk_00[44];
    u16 unk_2C;
    u8 unk_2E[34];
    ColorAdjustment color;
};

struct BattleHeaderPartyView {
    u8 unk_00[36];
    u8 status;
    u8 unk_25;
    u16 hp;
};

struct BattleHeaderSide {
    u16 unk_00, hp, status, flags, dvs, unk_0A;
    ColorAdjustment color;
};

struct BattleHeaderView {
    u8 unk_00, unk_01, enabled, unk_03;
    u16 command;
    u8 unk_06[6];
    struct BattleHeaderSide sides[2];
};

typedef struct {
    u32 data[160];
} unk_D_84195280;

typedef struct { u32 mask; u32 other; u8 count; u8 entries[13][4]; } BattleTextRecord;

struct Change { s16 kindValue; u16 value, maximum, status, dvs, timer; f32 delta; u8 *name; u8 species, level, kind, pad; };

    struct Snapshot { u8 prefix[44]; struct Change changes[2]; };

struct BattleSnapshotDisplayState {
    u32 name;
    f32 value;
    u16 maximum, status, dvs;
    u8 level, species;
    u8 tail[8];
};

struct BattleSnapshotSideChange {
    s16 start;
    u16 value, maximum, status, dvs, timer;
    f32 delta;
    u32 name;
    u8 species, level, kind, pad;
};

struct BattleSnapshotStatusChange {
    s16 start;
    u16 timer, value;
};

struct BattleSnapshotState {
    u8 kind, flags;
    u16 enabled, command, duration;
    u8 prefix[36];
    struct BattleSnapshotSideChange changes[2];
    struct BattleSnapshotStatusChange statuses[2];
    u8 remainder[536];
};

struct unk_D_84195248 {
    u8 *inputs[2];
    u8 unk08, selected, input0, input1, active, phase, kind, unk0F;
    u8 unk10[8];
};

struct BattleSnapshotPartyMember {
    u8 bytes[88];
};

struct BattleSnapshotParty {
    u8 prefix[24];
    struct BattleSnapshotPartyMember members[6];
};

typedef struct { u32 words[0xA0]; } Copy84137BD4;

struct unk_D_8419A008 {
    s32 unk00, unk04;
    u32 elapsed;
    s16 fraction, unk0E, unk10;
    u8 flags;
};

typedef struct unk_D_8419C0C0 {
    /* 0x00 */ u8 tag;
    /* 0x01 */ char name[0x79];
} unk_D_8419C0C0; // size = 0x7A

typedef struct unk_func_84140474 {
    /* 0x00 */ s16 unk_00[5];
    /* 0x0A */ s16 x;
    /* 0x0C */ s16 y;
    /* 0x0E */ s16 width;
    /* 0x10 */ s16 height;
} unk_func_84140474;

typedef struct {
    u8 unk_00[2];
    u8 moves[4];
    u8 unk_06[2];
    u32 experience;
    u8 unk_0C[12];
    u8 pps[4];
    u8 unk_1C;
    u8 level;
    u8 unk_1E[8];
    u16 hp;
    u16 max_hp;
    u8 unk_2A[46];
} Candidate84141D1CPokemon;

typedef struct {
    u8 unk_00[8];
    u8 count;
    u8 unk_09;
    u8 active_slot;
    u8 unk_0B[13];
    Candidate84141D1CPokemon mons[6];
} Candidate84141D1CParty;

typedef struct { u8 pad0[0x26]; u16 cur; u16 hp; } Sub58;

typedef struct { u8 pad0[0x18]; Sub58 s; u8 pad[0x58 - 0x18 - 0x2A]; } Mon58;

typedef struct {
    u32 name;
    f32 value;
    u16 maximum;
    u8 unk_0A;
    u8 status;
    u16 dvs;
    u8 level;
    u8 species;
    u8 unk_10[8];
} BattleSnapshotDisplay;

typedef struct {
    u8 unk_00[0x24];
    u8 status;
    u8 unk_25;
    u16 hp;
    u8 unk_28[0x30];
} PartyMon;

typedef struct {
    u8 unk_00[8];
    u8 count;
    u8 unk_09[15];
    PartyMon mons[6];
} Party;

typedef struct {
    u8 kind;
    u8 pad01[7];
    u8 flags;
    u8 pad09;
    s16 x;
    s16 y;
    u8 pad0E[4];
    s16 x1;
    s16 y1;
    s16 x2;
    s16 y2;
    u8 pad1A[8];
    u8 r, g, b, a;
} Candidate84142B78Record;

typedef struct Unk8414327C {
    /* 0x00 */ u8 unk0;
    /* 0x01 */ u8 index;
    /* 0x02 */ u16 unk2;
    /* 0x04 */ s32 unk4;
    /* 0x08 */ u8 unk8;
    /* 0x09 */ u8 unk9;
    /* 0x0A */ s16 unkA;
    /* 0x0C */ s16 unkC;
} Unk8414327C;

typedef struct {
    u8 unk_00[2];
    u8 effect;
    u8 unk_03;
    u8 unk_04[8];
    s32 amount;
    u8 unk_10[0x10];
} Calc_841487A8;

typedef struct { s64 unk0; u8 pad8[4]; s32 dmg; u8 pad10[4]; u8 *unk_14; } F84148D54_Ctx;

typedef struct { u8 b[0xCC]; } F84148D54_Rec;

typedef struct Fragment79DamageContext { u8 unk_00, unk_01; u8 effect, power, type, level; u8 unk_06, unk_07; u16 attack, defense; s32 damage; u8 *attacker, *defender; u8 *unk_18; u8 *unk_1C; } Fragment79DamageContext;

typedef struct unk_D_841951F0_9D4 {
    u8 unk_00[0x40];
    u32 unk_40_31 : 4;
    u32 unk_40_27 : 1; // Gates effect 41 in func_84149928.
} unk_D_841951F0_9D4;

typedef struct {
    u8 flags;
    u8 unk1;
    u8 b2[2];
    u8 c4[2];
    u8 c6[2];
    u8 unk8[2];
    u16 hA[2];
    u16 hE[2];
    u16 h12[2];
    u16 h16[2];
    u16 h1A[2];
    u16 h1E[2];
    u16 h22[2];
    u8 unk26[6];
    s32 w2C[2];
    s32 w34[2];
} A59CSub;

typedef struct {
    u8 unk0[0x3E];
    u16 hp;
    u16 hq;
    u8 unk42[0x16];
} A59CMon;

typedef struct {
    u8 b0;
    u8 flags;
    u8 idx[2];
    A59CSub sub;
} A59CEnt;

typedef struct {
    u8 flags;
    u8 count;
    u16 u2;
    u16 u4;
    u16 u6;
    u16 u8_;
    u8 padA[6];
    s32 w10;
    s32 w14;
    s32 w18;
    s32 w1C;
    s32 w20;
    s32 w24;
    A59CEnt ent[2];
} A59CRec;

typedef struct { u8 unk00[0x58]; } TeamRecord;

typedef struct unk_func_84154B0C {
    /* 0x00 */ u8 unk_00[0x42];
    /* 0x42 */ u16 unk_42;
    /* 0x44 */ u8 unk_44[0x88];
} unk_func_84154B0C; // size = 0xCC

typedef struct {
    u8 unk_00;
    u8 selected_side;
    u8 moves[2];
    u8 unk_04[6];
    u16 amount_0A[2];
    u16 amount_0E[2];
    u16 amount_12[2];
    u16 amount_16[2];
    u16 amount_1A[2];
    u8 unk_1E[4];
    u16 amount_22[2];
    u16 amount_26[2];
    u8 unk_2A[0x34 - 0x2A];
    u32 scale_34[2];
} Fragment79EffectView;

typedef struct {
    u8 unk_00[12];
    s32 amount;
    const u8 *mon;
    const u8 *opponent;
    const u8 *side_record;
    const u8 *other_record;
} Fragment79DamageCalculation;

typedef struct unk_func_8414CB10 {
    /* 0x00 */ u8 *mon;
    /* 0x04 */ u8 unk_04[12];
} unk_func_8414CB10; // size = 0x10

typedef struct {
    /* 0x00 */ u8 flags;
    /* 0x01 */ u8 unk01;
    /* 0x02 */ u8 moves[2];
    /* 0x04 */ u8 unk04[2];
    /* 0x06 */ u8 unk06[2];
    /* 0x08 */ u8 unk08[2];
    /* 0x0A */ u16 unk0A[2];
    /* 0x0E */ u16 unk0E[2];
    /* 0x12 */ u16 unk12[2];
    /* 0x16 */ u16 unk16[2];
    /* 0x1A */ u16 unk1A[2];
    /* 0x1E */ u16 unk1E[2];
    /* 0x22 */ u16 unk22[2];
    /* 0x26 */ u8 unk26[6];
    /* 0x2C */ s32 unk2C[2];
    /* 0x34 */ s32 unk34[2];
} Frag79Eval;

typedef struct {
    /* 0x00 */ u8 unk00;
    /* 0x01 */ u8 unk01;
    /* 0x02 */ u8 unk02[2];
    /* 0x04 */ Frag79Eval eval;
} Frag79Entry; // size 0x40

typedef struct unk_func_8414FB24 {
    /* 0x00 */ u8 unk_00[0x2E];
    /* 0x2E */ u8 unk_2E[2];
} unk_func_8414FB24;

typedef struct {
    u8 flags;
    u8 unk_01[7];
    u8 selected[2];
    u8 unk_0A[42];
    u32 score[2];
} BattlePlanScoreHeader;

typedef struct {
    u8 unk_00[13];
    u8 stages[7];
} BattlePlanStageRecord;

typedef struct B0Ent841524B4 {
    /* 0x00 */ u8 unk_00[0x24];
    /* 0x24 */ u8 active;
    /* 0x25 */ u8 unk_25;
    /* 0x26 */ u16 hp;
    /* 0x28 */ u8 unk_28[0x30];
} B0Ent841524B4; // size = 0x58

typedef struct B0Side841524B4 {
    /* 0x00 */ u8 unk_00[8];
    /* 0x08 */ u8 count;
    /* 0x09 */ u8 unk_09[0xF];
    /* 0x18 */ B0Ent841524B4 ents[1];
} B0Side841524B4;

struct unk_D_8419E780 {
    u8 unk_00[0x15];
    u8 unk_15;
    u8 unk_16[0xCC - 0x16];
};

typedef struct F79Flags { u8 a, b, c, d; } F79Flags;

typedef struct {
    u8 flags;
    u8 moves[4];
    u8 unk_05[6];
    u8 unk_0B;
    u8 unk_0C[2];
    u16 attack, defense, speed, special_attack, special_defense;
} MoveStatRecord;

typedef struct {
    u8 flags, phase, unk_02, moves[4], unk_07;
    u16 attack, defense, speed, special_attack, special_defense;
    MoveStatRecord records[12];
} MoveStatSide;

typedef struct {
    f32 field_00;
    f32 field_04;
    f32 field_08;
    f32 field_0C;
    s16 value;
    u8 unknown_12[2];
} Fragment79TerrainPointView;

typedef struct {
    /* 0x00 */ f32 posX;
    /* 0x04 */ f32 rotation;
    /* 0x08 */ f32 RentalSlotAnimData_PosePhase;
    /* 0x0C */ f32 unk_0C;
    /* 0x10 */ s16 unk_10;
} WaterHeightNode;

typedef struct {
    /* 0x0000 */ f32 waveScale;
    /* 0x0004 */ s16 counter;
    /* 0x0006 */ u8 unk_06[0x2];
    /* 0x0008 */ s16 limit;
    /* 0x000A */ u8 unk_0A[0x1006];
    /* 0x1010 */ WaterHeightNode nodes[16][16];
} WaterHeightMap;

typedef struct Strip400Node_79 {
    f32 unk_00;
    f32 unk_04;
    f32 unk_08;
    f32 unk_0C;
} Strip400Node_79;

typedef struct Strip400State_79 {
    s16 unk_00;
    s16 unk_02;
    s16 unk_04;
    s16 unk_06;
    f32 unk_08;
    f32 unk_0C;
    f32 unk_10;
    f32 unk_14;
    f32 unk_18;
    f32 unk_1C;
    f32 unk_20;
    f32 unk_24;
    s16 unk_28;
    s16 unk_2A;
    Vtx *vertices;
    Color_RGB8 color;
    Color_RGB8 environment_color;
    u8 unknown_36[2];
    Strip400Node_79 nodes[400];
} Strip400State_79;

typedef struct Radial20Node_79 { f32 unk_00; u8 unk_04; u8 pad_05[3]; f32 unk_08; f32 unk_0C; f32 unk_10; f32 unk_14; f32 unk_18; f32 unk_1C; f32 unk_20; f32 unk_24; u8 pad_28[0x20]; } Radial20Node_79;

typedef struct Radial20_79 { s16 unk_000; s16 unk_002; s16 unk_004; s16 unk_006; u8 pad_008[0x40]; Radial20Node_79 unk_048[20]; } Radial20_79;

typedef struct {
    f32 ordinal;
    u8 alpha;
    u8 unknown_05[3];
    f32 scale;
    f32 angle;
    Vec3f position;
    Vec3f velocity;
    u8 unknown_28[0x20];
} Fragment79RadialNode;

typedef struct {
    s16 active;
    s16 resource;
    s16 age;
    s16 duration;
    s16 type;
    u8 r, g, b, a, er, eg, eb;
    u8 unknown_11[3];
    f32 field_14;
    f32 field_18;
    u8 unknown_1C[0x1C];
    s32 field_38[3];
    u8 unknown_44[4];
    Fragment79RadialNode nodes[20];
} Fragment79RadialState;

typedef struct Radial20Complete_79 { s16 unk_000; s16 unk_002; s16 unk_004; s16 unk_006; s16 unk_008; u8 pad_00A[0x3E]; Radial20Node_79 unk_048[20]; } Radial20Complete_79;

typedef struct {
    s16 active, resource, age, duration, type;
    Color_RGBA8 color;
    Color_RGB8 environment_color;
    u8 unknown_11[3];
    f32 field_14, field_18;
    Vtx *vertices;
    u8 unknown_20[40];
    Fragment79RadialNode nodes[20];
} Fragment79RadialRenderState;

typedef struct {
    f32 x, y, z;
    f32 nx, ny, nz;
    s16 s, t;
} Fragment79GridNode;

typedef struct {
    s16 age, duration, alpha;
    u8 unknown_06[2];
    f32 amplitude;
    Vtx *vertices;
    Mtx *matrix;
    Fragment79GridNode nodes[16][16];
} Fragment79GridState;

typedef struct {
    f32 x, y, z;
    f32 nx, ny, nz;
    s16 s, t;
    f32 phase;
} Fragment79PhaseGridNode;

typedef struct {
    s16 age, duration, alpha;
    u8 unk_06[2];
    f32 amplitude;
    Vtx *vertices;
    Mtx *matrix;
    Fragment79PhaseGridNode nodes[16][16];
} Fragment79PhaseGridState;

typedef struct {
    s16 age, duration, alpha;
    u8 unk_06[2];
    f32 amplitude;
    Vtx *vertices;
    Mtx *matrix;
    Fragment79GridNode nodes[16][16];
} Fragment79FlatGridState;

typedef struct {
    u8 alpha;
    f32 scale;
    f32 angle;
    Vec3f position;
    Vec3f velocity;
    f32 previous_scale;
    f32 previous_angle;
    Vec3f previous_position;
    Vec3f previous_velocity;
} TrailSample;

typedef struct {
    s16 active;
    s16 age;
    s16 lifetime;
    s16 direction;
    u8 color[3];
    f32 scale;
    f32 scale_limit;
    f32 angle_step;
    Vtx *vertices;
    Vec3f anchor;
    u8 unk28[12];
    TrailSample samples[15];
} TrailStream;

typedef struct {
    s16 active;
    s16 age;
    s16 lifetime;
    s16 direction;
    u8 color[3];
    f32 scale_limit;
    f32 angle_step;
    f32 marker_rotation_z;
    Vtx *vertices;
    Vec3f anchor;
    u8 unk28[12];
    u8 *particle;
    TrailSample samples[15];
} OwnerTrailStream;

typedef struct {
    s16 active, age, lifetime, direction;
    u8 color[3];
    f32 scale_limit;
    f32 angle_step;
    Vtx *vertices;
    u8 *particle;
    TrailSample samples[15];
    f32 marker_scale;
} AnchorTrailStream;

typedef struct {
    u8 alpha;
    f32 scale;
    f32 angle;
    f32 unk0C;
    Vec3f position;
    Vec3f velocity;
    Vec3f acceleration;
    f32 previous_scale;
    Vec3f previous_position;
    Vec3f previous_velocity;
} TrailPoolSample;

typedef struct {
    s16 active, age, unk004, unk006, unk008;
    u8 color[3];
    f32 unk010, unk014, unk018;
    u8 unk01C[4];
    Vtx *vertices;
    Vec3f unk024;
    u8 unk030[16];
    TrailPoolSample samples[10];
} TrailPoolRecord;

typedef struct {
    u8 pad[0x88];
    Vtx *vertices;
} Func84169214State;

typedef struct {
    s16 unk_00, unk_02, unk_04, unk_06;
    f32 unk_08;
    Vec3f unk_0C;
} AuxiliaryEffectNode;

typedef struct {
    s16 unk_000;
    u8 unk002[2];
    AuxiliaryEffectNode unk_004[20];
} AuxiliaryEffect;

/* Function prototypes */
void func_84100044(u8 *arg0, s32 arg1);
s32 func_84100054(u8 *arg0, s32 arg1);
s32 func_84100074(u8 *arg0, s32 arg1);
void func_84100094(u8 *arg0);
s32 func_8410009C(u8 *arg0);
void func_84100134(void);
void func_84100174(u8 *arg0);
u8 * func_84100260(void);
u8 * func_84100328(void);
void func_84100348(u8 *arg0);
void func_84100350(u8 *arg0);
void func_841003AC(s32 arg0);
s32 Particle_CountActive(void);
s16 func_84100688(Func84100688Table *arg0, u32 arg1);
u8 * func_84100710(u8 *out, Func84100688Table **anim, s32 time);
u8 * func_84100874(u8 *out, Func84100688Table **anim, s32 time);
u8 * func_841009D8(u8 *out, Func84100688Table **anim, s32 time);
void func_84100B3C(u8 *arg0);
void func_84100C68(u8 *arg0);
void func_84100DE4(u8 *arg0);
void func_84101084(Func84100688Table **arg0, u8 *arg1);
void func_8410119C(u8 *arg0, u8 *arg1);
void func_841013F4(u8 *arg0, s16 arg1);
void func_84101888(s16 *arg0, void *arg1, u8 arg2, s16 *arg3);
void func_84101A08(f32 *arg0, u8 *arg1, u8 arg2);
void func_84101AF4(u8 *arg0, u8 *arg1);
void func_84101C00(u8 *arg0, Func84100688Table **arg1, u8 *arg2);
void func_84101D54(u8 *arg0);
void func_841027B4(u8 *arg0);
void func_8410291C(u8 *arg0);
void func_841029DC(void);
void func_84102B3C(u8 *record, void *matrix, s32 type);
Gfx * func_84102D38(Gfx *arg0, Gfx **arg1);
void BattleAnim_RegisterAssetTable(S1_arg1_func_80019420* arg0);
void func_8410358C(void);
void func_841036E8(SceneBackgroundRequest *arg0, s16 arg1);
void func_841037A0(MtxF* arg0);
void func_841046E0(u8 *arg0);
void func_8410474C(void);
s32 func_841047A4(u8 *arg0);
u8 * func_841047AC(void);
void func_8410488C(u8 *arg0);
void BattleAnim_SetModelAnimFrame(u8 *arg0, s16 arg1);
void BattleAnim_BindModelAnim(u8 *arg0, s16 arg1);
void BattleAnim_BindModelAnimReversed(u8 *arg0, s16 arg1);
void func_841049B4(u8* arg0);
s32 BattleAnim_IsModelAnimComplete(u8 *arg0);
void func_84104A00(u8 *arg0);
u8 * func_84104F54(u8 *arg0);
s32 func_84104FB0(u8 *arg0);
void func_841050E4(s32 arg0, S1_GraphNode *arg1);
void func_84105120(void);
void func_841052AC(void);
void func_8410545C(void);
void func_841054D4(void);
void func_841055D8(S1_unk_D_86002F34_00C *arg0);
Vec3f * func_84105880(Vec3f *arg0, Vec3f arg1, Vec3f arg2);
void func_84105988(u8 *arg0, u8 *arg1);
void func_84105A0C(u8 *arg0);
void func_84105A54(u8 *arg0, u8 *arg1);
void func_84105AD8(u8 *arg0);
void func_84105B20(u8 *arg0, u8 *arg1);
void func_84105B44(u8 *arg0);
void func_84105B58(u8 *arg0, u8 *arg1);
void func_84105B7C(u8 *arg0);
void func_84105B90(S1_unk_D_86002F34_00C *arg0);
void func_84105CA0(u8 *arg0);
void func_84105CA8(void);
void func_84105CB0(u8 *arg0);
void func_84105CB8(u8 *arg0);
void func_84105CC0(u8 *arg0);
void func_84105CC8(void);
void func_84105CC8_padding(void);
void func_84105CC8_padding2(void);
void func_84105CC8_padding3(void);
void func_84105CE8(void);
void func_84105CF0(void);
void func_84105CF8(u8 *arg0);
void func_84105D00(void);
u8 * func_84105D40(void);
s16 func_84105E9C(s16 sign, u16 range);
void func_84105F10(Vec3f *pos, Vec3f velocity, f32 scale);
void func_84105FC8(f32 *arg0, s16 arg1, ParticleEulerRange range, u8 *arg4);
void func_841063D8(s16 *rect, s16 mode, RectJitterRange range, s16 keep);
s16 func_84106540(void *arg0, void *arg1, u16 arg2, unsigned long arg3);
void func_841065E0(void *arg0, void *arg1, void *arg2, s16 arg3, f32 arg4);
void func_8410668C(u8 *arg0);
void func_84106AC4(u8 *arg0, u8 *arg1, s32 arg2, f32 arg3);
void func_84106F34(u8 *arg0, u8 *arg1);
void func_84107170(u8 *arg0, u8 *arg1);
void func_841076B8(u8 *root);
s32 func_841077E8(u8 *arg0);
s32 func_84107838(u8 *arg0);
s32 func_841078B8(u8 *arg0);
s32 func_84107948(u8 *arg0);
s32 func_84107998(u8 *arg0);
void func_84107B68(void);
void func_84107CE0(void);
void func_84107CEC(void);
void func_84107D0C(void);
void func_84107D24(void);
void func_84107D4C(void);
void func_84107D90(void);
void func_84107E08(void);
void func_84107E20(void);
void func_84107E70(void);
void func_84107F18(void);
void func_84107FC4(void);
void func_84108060(void);
void func_841080F8(void);
void func_84108190(void);
void func_84108228(void);
void func_841082C0(void);
void func_84108358(void);
void func_841083B0(void);
void func_84108630(void);
void func_8410878C(s32 arg0, ActivePokemon *arg1, ActivePokemon *arg2);
void func_84108974(s32 arg0);
void func_84108AF8(ActivePokemon *arg0);
void func_84108CE8(ActivePokemon *arg0);
void func_841091CC(void);
void func_84109460(s32 arg0);
S1_unk_D_86002F34_00C *func_841094A4(void); // PORT: the particle camera (was u32)
s32 BattleAnim_GetSecondaryOwnerSpecies(void);
void func_841094D4(u32 arg0);
u32 func_841094E0(void);
u32 func_841094EC(void);
f32 func_841094F8(void);
f32 func_84109544(void);
f32 func_84109590(void);
f32 func_841095DC(void);
void func_84109630(ActivePokemon *arg0, Vec3f *pos);
void func_84109780(void *position);
s32 func_841097E4(s32 arg0);
void func_84109A18(ActivePokemon *arg0, Vec3f *pos);
void func_84109B9C(u8 *arg0);
s32 func_84109BC0(s32 arg0, SceneDirectionalLight *arg1);
s32 func_84109E18(s32 arg0, SceneDirectionalLight *arg1);
s32 func_8410A074(s32 arg0, u8 *node);
s32 func_8410A274(u8 *arg0, s32 arg1);
s32 func_8410A284(s32 arg0, s32 arg1);
s32 func_8410A2A8(s32 arg0, s32 arg1);
void func_8410A444(void);
void func_8410A600(void);
void func_8410A6A4(void);
s32 func_8410A9D4(s32 arg0, u8 *arg1); // PORT: as defined in src/fragments/battle_engine/fragment79_379E90.c
void func_8410A9D4_tail_void(void);
s32 func_8410AE34(s32 arg0, s32 arg1);
void func_8410AF1C(void);
void func_8410AFD4(void);
void func_8410B08C(void);
void func_8410B1CC(void);
void func_8410B224(void);
void func_8410B27C(u8 *arg0, u8 *arg1);
void func_8410B2DC(u8 *arg0, u8 *arg1);
BattleCameraController *func_8410B330(u8 *arg0);
void func_8410B594(u8 *arg0);
void func_8410B60C(S1_unk_D_86002F34_00C *arg0, void *arg1, BattleCameraController *arg2, u8 *arg3);
void func_8410B704(S1_unk_D_86002F34_00C *arg0, void *arg1, BattleCameraController *arg2, u8 *arg3);
void func_8410C304(u8 *arg0, ActivePokemon *arg1, s32 arg2);
void func_8410C840(S1_unk_D_86002F34_00C *arg0, void *arg1, BattleCameraController *arg2, u8 *arg3);
void func_8410CD3C(S1_unk_D_86002F34_00C *arg0, ActivePokemon *arg1, s32 arg2);
void BattleAnim_UpdateCameraHeightTarget(u8 *arg0, u8 *arg1);
void BattleAnim_ModelDispatch_024(S1_unk_D_86002F34_00C *arg0, s32 arg1);
void func_8410D174(S1_unk_D_86002F34_00C *arg0, void *arg1);
void BattleAnim_AdjustCameraDistanceMild(BattleCameraController *arg0, f32 distance, s16 angle_x, s16 angle_y, u8 *origin, u8 *target);
void BattleAnim_AdjustCameraDistanceLowerBands(BattleCameraController *arg0, f32 distance, s16 angle_x, s16 angle_y, u8 *origin, u8 *target);
void BattleAnim_AdjustCameraDistanceStrong(BattleCameraController *arg0, f32 distance, s16 angle_x, s16 angle_y, u8 *origin, u8 *target);
void BattleAnim_AdjustCameraDistance(BattleCameraController *arg0, f32 distance, s16 pitch, s16 angle, u8 *from, u8 *to);
void func_8410E688(S1_unk_D_86002F34_00C *arg0, ActivePokemon *arg1);
void func_8410E7D0(u8 *arg0, ActivePokemon *arg1);
void func_8410E8E4(S1_unk_D_86002F34_00C *arg0, ActivePokemon *arg1);
void BattleAnim_ModelDispatch_072(S1_unk_D_86002F34_00C *arg0, ActivePokemon *arg1);
void func_8410F0D0(S1_unk_D_86002F34_00C *arg0, u8 *arg1);
void BattleAnim_ModelDispatch_127(S1_unk_D_86002F34_00C *arg0, u8 *arg1);
void func_8410F3E8(S1_unk_D_86002F34_00C *arg0, void *arg1);
void BattleAnim_ModelDispatch_148(S1_unk_D_86002F34_00C *arg0, s32 arg1);
void BattleAnim_ModelDispatch_149(S1_unk_D_86002F34_00C *arg0, s32 arg1);
void func_8410F78C(S1_unk_D_86002F34_00C *arg0, s32 arg1);
void BattleAnim_ModelDispatch_156(S1_unk_D_86002F34_00C *arg0, s32 arg1);
void BattleAnim_ModelDispatch_134(u8 *arg0, s32 arg1);
void func_8410F92C(u8 *arg0, f32 arg1);
void BattleAnim_ModelDispatch_162(u8 *arg0, s32 arg1);
void BattleAnim_ModelDispatch_163(u8 *arg0, s32 arg1);
void func_8410F9FC(u8 *arg0, ActivePokemon *arg1);
void BattleAnim_ModelDispatch_170(u8 *arg0, ActivePokemon *arg1);
void BattleAnim_ModelDispatch_204(S1_unk_D_86002F34_00C *arg0, s32 arg1);
void BattleAnim_ModelDispatch_029(S1_unk_D_86002F34_00C *arg0, s32 arg1);
void BattleAnim_ModelDispatch_030(S1_unk_D_86002F34_00C *arg0, s32 arg1);
void BattleAnim_ModelDispatch_057(S1_unk_D_86002F34_00C *arg0, s32 arg1);
void BattleAnim_ModelDispatch_058(S1_unk_D_86002F34_00C *arg0, s32 arg1);
void BattleAnim_ModelDispatch_064(S1_unk_D_86002F34_00C *arg0, s32 arg1);
void BattleAnim_ModelDispatch_065(S1_unk_D_86002F34_00C *arg0, s32 arg1);
void func_84110118(S1_unk_D_86002F34_00C *arg0, s32 arg1);
void BattleAnim_ModelDispatch_190(u8 *arg0, ActivePokemon *arg1);
void BattleAnim_ModelDispatch_001(u8 *arg0, ActivePokemon *arg1);
void BattleAnim_ModelDispatch_078(u8 *arg0, ActivePokemon *arg1);
void BattleAnim_ModelDispatch_099(u8 *arg0, ActivePokemon *arg1);
void BattleAnim_ModelDispatch_085(u8 *arg0, ActivePokemon *arg1);
void BattleAnim_ModelDispatch_106(u8 *arg0, ActivePokemon *arg1);
void BattleAnim_ModelDispatch_036(u8 *arg0, ActivePokemon *arg1);
void BattleAnim_ModelDispatch_043(u8 *arg0, ActivePokemon *arg1);
void BattleAnim_ModelDispatch_218(u8 *arg0, void *arg1);
void func_84110718(u8 *arg0, ActivePokemon *arg1);
void BattleAnim_ModelDispatch_079(S1_unk_D_86002F34_00C *arg0, void *arg1);
void BattleAnim_ModelDispatch_191(S1_unk_D_86002F34_00C *arg0, void *arg1);
void BattleAnim_ModelDispatch_184(S1_unk_D_86002F34_00C *arg0, void *arg1);
void BattleAnim_ModelDispatch_093(u8 *arg0, void *arg1);
void BattleAnim_ModelDispatch_113(u8 *arg0, u8 *arg1);
void BattleAnim_ModelDispatch_141(u8 *arg0, ActivePokemon *arg1);
void BattleAnim_UpdateCameraFromInput(u8 *arg0, u8 *arg1);
void BattleAnim_ModelDispatch_009(u8 *arg0, ActivePokemon *arg1);
void BattleAnim_ModelDispatch_176(S1_unk_D_86002F34_00C *arg0, s32 arg1);
void BattleAnim_ModelDispatch_022(u8 *arg0, ActivePokemon *arg1);
void BattleAnim_ModelDispatch_023(u8 *arg0, u8 *arg1);
void BattleAnim_ModelDispatch_015(u8 *arg0, ActivePokemon *arg1);
void BattleAnim_ModelDispatch_016(u8 *arg0, ActivePokemon *arg1);
void BattleAnim_ModelDispatch_044(u8 *arg0, void *arg1);
void BattleAnim_ModelDispatch_071(u8 *arg0, void *arg1);
void func_8411123C(u8 *arg0, s32 arg1);
void func_841113F8(ActivePokemon *arg0, s32 arg1);
void BattleAnim_UpdateAudioProjections(u8 *arg0, u8 *arg1);
void BattleAnim_RunCameraStageCallbacks(u8 *arg0, u8 *arg1);
void BattleAnim_AllocateSideObjects(void);
void func_84111BEC(ActivePokemon *arg0);
void func_84111C1C(void);
void func_84111C1C_padding(void);
void func_84111C44(void);
void func_84111C6C(void);
void func_84111DB4(ActivePokemon *arg0, s32 arg1);
void func_84111E80(ActivePokemon *arg0, s32 arg1);
void BattleAnim_ClearFinishedEventTrack(ActivePokemon *arg0);
s32 func_84111FA4(ActivePokemon *arg0);
void func_8411200C(ActivePokemon *arg0);
void func_841120A4(ActivePokemon *arg0);
void func_841120AC(ActivePokemon *arg0, s32 arg1, s32 arg2);
void func_84112290(ActivePokemon *arg0);
void func_841122D4(ActivePokemon *arg0);
void func_84112324(ActivePokemon *arg0);
s32 func_84112418(ActivePokemon *arg0);
void func_84112464(ActivePokemon *arg0);
void func_8411259C(void);
void BattleAnim_RunObjectCallbacks(ActivePokemon *arg0);
void func_841126C8(ActivePokemon *arg0);
void func_84112704(ActivePokemon *arg0);
void BattleAnim_LoadModelResource(ActivePokemon *arg0);
void func_8411281C(ActivePokemon *arg0);
void func_8411283C(ActivePokemon *arg0);
void func_8411293C(ActivePokemon *arg0, S1_unk_D_86002F58_004_000 *arg1, s16 arg2);
void func_841129E8(ActivePokemon *arg0, s16 arg1, s32 arg2);
void func_84112A40(ActivePokemon *arg0);
void func_84112B44(ActivePokemon *arg0);
void BattleAnim_LoadSpecialModel(ActivePokemon *arg0);
void func_84112DB8(void);
void func_84112EAC(ActivePokemon *arg0);
void func_84112EDC(ActivePokemon *arg0);
void func_84112FD0(u8 *arg0, u16 arg1, Func80041FA0State arg2, s32 arg3);
void func_84113014(ActivePokemon *arg0);
s32 func_84113400(ActivePokemon *arg0);
s32 func_84113430(ActivePokemon *arg0);
void func_8411346C(s32 arg0);
void func_841134A0(ActivePokemon *arg0);
void func_841134D8(ActivePokemon *arg0);
void BattleAnim_LoadSpeciesCameraPreset(ActivePokemon *arg0);
void func_841136E8(ActivePokemon *arg0);
void func_841137F0(ActivePokemon *arg0);
void func_841137F8(ActivePokemon *arg0);
void func_8411388C(ActivePokemon *arg0);
void func_84113920(ActivePokemon *arg0);
s32 func_841139D0(ActivePokemon *arg0);
void BattleAnim_Dispatch_001(ActivePokemon *arg0);
void BattleAnim_Dispatch_190(ActivePokemon *arg0);
void BattleAnim_Dispatch_002(ActivePokemon *arg0);
void func_84113D38(ActivePokemon *arg0);
void BattleAnim_Dispatch_218(ActivePokemon *arg0);
void BattleAnim_ConfigureGuardedCategoryCamera(ActivePokemon *arg0);
void func_84114600(ActivePokemon *arg0);
void func_84114678(ActivePokemon *arg0);
void func_84114804(ActivePokemon *arg0);
void BattleAnim_Dispatch_015(ActivePokemon *arg0);
void func_84114A04(ActivePokemon *a);
void BattleAnim_UpdateMoveTimeline(ActivePokemon *arg0);
void BattleAnim_Dispatch_017(ActivePokemon *arg0);
void BattleAnim_Dispatch_043(ActivePokemon *arg0);
void func_841155B0(ActivePokemon *arg0);
void BattleAnim_Dispatch_044(ActivePokemon *arg0);
void BattleAnim_Dispatch_045(ActivePokemon *arg0);
void BattleAnim_Dispatch_050(ActivePokemon *arg0);
void func_84115940(ActivePokemon *arg0);
void func_84115988(ActivePokemon *arg0);
void BattleAnim_Dispatch_051(ActivePokemon *arg0);
void BattleAnim_UpdateBurrowTransition(ActivePokemon *arg0);
void BattleAnim_Dispatch_106(ActivePokemon *arg0);
void func_84115D4C(ActivePokemon *arg0);
void func_84115D98(ActivePokemon *arg0);
void BattleAnim_Dispatch_107(ActivePokemon *arg0);
void BattleAnim_Dispatch_108(ActivePokemon *arg0);
void BattleAnim_Dispatch_057(ActivePokemon *arg0);
void func_84116010(ActivePokemon *arg0);
void BattleAnim_Dispatch_058(ActivePokemon *arg0);
void BattleAnim_Dispatch_059(ActivePokemon *arg0);
void func_84116410(ActivePokemon *arg0);
void func_84116460(ActivePokemon *arg0);
void BattleAnim_Dispatch_156(ActivePokemon *arg0);
void func_84116604(ActivePokemon *arg0);
void func_841166C4(ActivePokemon *arg0);
void func_84116808(ActivePokemon *arg0);
void func_841168A0(ActivePokemon *arg0);
void BattleAnim_Dispatch_113(ActivePokemon *arg0);
void BattleAnim_Dispatch_114(ActivePokemon *arg0);
void func_84116A3C(ActivePokemon *arg0);
void BattleAnim_ConfigureAnimationCamera(ActivePokemon *arg0);
void func_84116EB4(ActivePokemon *arg0);
void BattleAnim_BeginMoveAnimation(ActivePokemon *arg0);
void BattleAnim_InitializeCategoryAction(ActivePokemon *arg0);
void func_841175D4(ActivePokemon *arg0);
void func_84117648(ActivePokemon *arg0);
void func_841176E0(ActivePokemon *arg0);
void BattleAnim_UpdateMoveFramesAndCamera(ActivePokemon *arg0);
void func_84117880(ActivePokemon *arg0);
void func_84117948(ActivePokemon *arg0);
void func_841179C4(ActivePokemon *arg0);
void func_84117A24(ActivePokemon *arg0);
void BattleAnim_DispatchActionFeedback(ActivePokemon *arg0);
s32 func_84117CAC(ActivePokemon *arg0);
void func_84117CEC(ActivePokemon *arg0);
void func_84117DC4(ActivePokemon *arg0);
void BattleAnim_UpdateTimedMoveEvents(ActivePokemon *arg0);
void func_84118138(ActivePokemon *arg0);
void func_841182E0(ActivePokemon *a);
void func_8411845C(ActivePokemon *arg0);
void func_8411854C(ActivePokemon *arg0);
void func_8411862C(ActivePokemon *arg0);
void func_84118704(ActivePokemon *arg0);
void func_84118754(ActivePokemon *arg0);
void func_84118794(ActivePokemon *arg0);
void BattleAnim_DispatchAnimationStart(ActivePokemon *arg0);
void BattleAnim_Dispatch_064(ActivePokemon *arg0);
void BattleAnim_DispatchCategoryRecord(ActivePokemon *arg0);
void BattleAnim_RefreshCategoryCamera(ActivePokemon *arg0);
void BattleAnim_UpdateCategoryActionTimeline(ActivePokemon *arg0);
void BattleAnim_Dispatch_197(ActivePokemon *arg0);
void BattleAnim_DispatchDelayedCategory(ActivePokemon *arg0);
void BattleAnim_Dispatch_199(ActivePokemon *arg0);
void func_84119630(ActivePokemon *arg0);
void func_84119908(ActivePokemon *arg0);
void BattleAnim_UpdateModelEventSequence(ActivePokemon *arg0);
void BattleAnim_Dispatch_120(ActivePokemon *arg0);
void BattleAnim_InitializeCategorySequence(ActivePokemon *arg0);
void func_84119F24(ActivePokemon *arg0);
void BattleAnim_Dispatch_141(ActivePokemon *arg0);
void BattleAnim_Dispatch_142(ActivePokemon *arg0);
void BattleAnim_Dispatch_143(ActivePokemon *arg0);
void func_8411A310(ActivePokemon *arg0);
void func_8411A3D4(ActivePokemon *arg0);
void BattleAnim_Dispatch_036(ActivePokemon *arg0);
void BattleAnim_Dispatch_037(ActivePokemon *arg0);
void func_8411A544(ActivePokemon *arg0);
void func_8411A620(ActivePokemon *arg0);
void BattleAnim_Dispatch_225(ActivePokemon *arg0);
void BattleAnim_Dispatch_226(ActivePokemon *arg0);
void BattleAnim_ResetPackedModelState(ActivePokemon *arg0);
void BattleAnim_Dispatch_023(ActivePokemon *arg0);
void BattleAnim_Dispatch_024(ActivePokemon *arg0);
void func_8411A964(ActivePokemon *arg0);
void BattleAnim_Dispatch_163(ActivePokemon *arg0);
void BattleAnim_Dispatch_164(ActivePokemon *arg0);
void BattleAnim_Dispatch_127(ActivePokemon *arg0);
void func_8411ABAC(ActivePokemon *arg0);
void BattleAnim_Dispatch_129(ActivePokemon *arg0);
void BattleAnim_Dispatch_101(ActivePokemon *arg0);
void BattleAnim_Dispatch_099(ActivePokemon *arg0);
void func_8411AEA8(ActivePokemon *arg0);
void func_8411AF6C(ActivePokemon *arg0);
void BattleAnim_Dispatch_092(ActivePokemon *arg0);
void func_8411B070(ActivePokemon *arg0);
void func_8411B160(ActivePokemon *arg0);
void func_8411B1F4(ActivePokemon *arg0);
void BattleAnim_Dispatch_079(ActivePokemon *arg0);
void BattleAnim_Dispatch_080(ActivePokemon *arg0);
void BattleAnim_Dispatch_148(ActivePokemon *arg0);
void BattleAnim_Dispatch_149(ActivePokemon *arg0);
void func_8411B5A8(ActivePokemon *arg0);
void func_8411B710(ActivePokemon *arg0);
void func_8411B75C(ActivePokemon *arg0);
void BattleAnim_Dispatch_177(ActivePokemon *arg0);
void func_8411B898(ActivePokemon *arg0);
void func_8411BAB8(ActivePokemon *arg0);
void BattleAnim_InitializePackedModelState(ActivePokemon *arg0);
void BattleAnim_Dispatch_086(ActivePokemon *arg0);
void BattleAnim_UpdateCategoryCameraSequence(ActivePokemon *arg0);
void BattleAnim_Dispatch_169(ActivePokemon *arg0);
void func_8411C310(ActivePokemon *arg0);
void BattleAnim_UpdateSideTrackViewportTransition(ActivePokemon *arg0);
void func_8411C8A0(ActivePokemon *arg0);
void BattleAnim_Dispatch_184(ActivePokemon *arg0);
void func_8411C9DC(ActivePokemon *arg0);
void BattleAnim_Dispatch_239(ActivePokemon *arg0);
void func_8411CC2C(ActivePokemon *arg0);
void BattleAnim_UpdateSideViewportTransition(ActivePokemon *arg0);
void BattleAnim_Dispatch_232(ActivePokemon *arg0);
void BattleAnim_Dispatch_233(ActivePokemon *arg0);
void BattleAnim_UpdateTimedEffectSequence(ActivePokemon *arg0);
void BattleAnim_Dispatch_204(ActivePokemon *arg0);
void BattleAnim_Dispatch_205(ActivePokemon *arg0);
void BattleAnim_Dispatch_211(ActivePokemon *arg0);
void func_8411D388(ActivePokemon *arg0);
void BattleAnim_Dispatch_008(ActivePokemon *arg0);
void BattleAnim_Dispatch_009(ActivePokemon *arg0);
void BattleAnim_Dispatch_246(ActivePokemon *arg0);
void BattleAnim_Dispatch_247(ActivePokemon *arg0);
void func_8411D65C(void);
void BattleAnim_InitializeActorFromSide(ActivePokemon *arg0);
void func_8411D9B4(void);
void func_8411DA4C(void);
void BattleAnim_UpdateBothSideCallbacks(void);
void func_8411F598(void);
void func_8411F688(S1_unk_D_86002F34_00C *arg0, S1_unk_D_86002F34_00C *arg1);
void func_8411F710(void);
void func_8411F718(void);
s32 n_alResampleParam(void);
s32 func_8411F770(ActivePokemon *arg0);
s32 func_8411F794(s32 arg0);
s32 func_8411F7E0(s32 arg0);
s32 func_8411F82C(s32 arg0);
s32 func_8411F878(s32 arg0);
s32 func_8411F8C4(s32 arg0);
void func_8411F90C(s32 arg0, s32 arg1);
void func_8411F94C(void *arg0, void *arg1);
void func_8411F9D8(s32 arg0, s32 arg1);
void func_8411FB2C(s32 arg0, s32 arg1);
void func_8411FB2C_padding(void);
void func_8411FB60(s32 arg0, s32 arg1);
void func_8411FB8C(s32 arg0, s32 arg1);
void func_8411FBB8(s32 arg0, s32 arg1);
void func_8411FBE4(s32 arg0, s32 arg1);
void func_8411FC10(s32 arg0, s32 arg1);
void func_8411FC3C(s32 arg0, s32 arg1);
void func_8411FC68(s32 arg0, s32 arg1);
void func_8411FC94(s32 arg0, s32 arg1);
void func_8411FCF4(s32 arg0, s32 arg1);
void func_8411FD20(s32 arg0, s32 arg1);
void func_8411FD4C(s32 arg0, s32 arg1);
void func_8411FD78(s32 arg0, s32 arg1);
void func_8411FDA4(s32 arg0, s32 arg1);
void func_8411FDD0(s32 arg0, s32 arg1);
void func_8411FDFC(s32 arg0, s32 arg1);
void func_8411FE28(s32 arg0, s32 arg1);
void func_8411FE54(s32 arg0, s32 arg1);
s32 func_8411FE80(void);
void func_8411FEAC(u8 arg0, u16 arg1, u8 arg2);
void func_8411FEFC(void);
void func_8411FF1C(void);
f32 * func_841202D0(f32 *arg0, f32 *arg1);
s16 * func_841202F0(s16 *arg0, s16 *arg1);
void func_8412063C(ActivePokemon *arg0);
void BattleAnim_InitActorFromActionFlags(ActivePokemon *arg0);
void func_84120AC4(void *arg0, void *arg1);
void func_84120E7C(ActivePokemon *arg0);
void func_841210CC(ActivePokemon *arg0);
void func_84121130(ActivePokemon *arg0);
void func_84121260(ActivePokemon *arg0);
void BattleAnim_UpdateStagedTurn(ActivePokemon *arg0);
void func_8412142C(ActivePokemon *arg0);
void func_841214C0(ActivePokemon *arg0);
void func_84121708(ActivePokemon *arg0);
void func_84121724(ActivePokemon *arg0);
void func_841217C8(ActivePokemon *arg0);
void func_841217E4(ActivePokemon *arg0);
void func_841218EC(ActivePokemon *arg0);
void BattleAnim_UpdateWideOscillation(ActivePokemon *arg0);
void func_84121AB8(ActivePokemon *arg0);
void func_84121B18(ActivePokemon *arg0);
void func_84121CAC(ActivePokemon *arg0);
void func_84121DE8(ActivePokemon *arg0);
void func_8412230C(ActivePokemon *arg0);
void func_84122448(ActivePokemon *arg0);
void func_84122990(ActivePokemon *arg0);
void func_84122998(ActivePokemon *arg0);
void func_84122A04(ActivePokemon *arg0);
void BattleAnim_UpdateTerrainPose(ActivePokemon *arg0);
void func_84122A78(ActivePokemon *arg0);
void func_84122AB8(ActivePokemon *arg0);
void func_84122C94(ActivePokemon *arg0);
void func_84122D74(ActivePokemon *arg0);
void func_84122DD8(ActivePokemon *arg0);
void BattleAnim_InitSignedRotatedMotion(ActivePokemon *arg0);
void func_84123034(ActivePokemon *arg0);
void BattleAnim_InitRotatedMotion(ActivePokemon *arg0);
void BattleAnim_UpdateRotatedMotion(ActivePokemon *arg0);
void BattleAnim_InitAuxiliaryGravityMotion(ActivePokemon *arg0);
void BattleAnim_UpdateAuxiliaryGravityMotion(ActivePokemon *arg0);
void func_84123828(ActivePokemon *arg0);
void func_84123858(ActivePokemon *arg0);
void func_84123914(ActivePokemon *arg0);
void func_8412391C(ActivePokemon *arg0);
void func_841239E0(ActivePokemon *arg0);
void func_84123A90(ActivePokemon *arg0);
void func_84123B08(ActivePokemon *arg0);
void func_84123CD8(ActivePokemon *arg0);
void BattleAnim_UpdateTimedOscillation(ActivePokemon *arg0);
void func_84123E74(ActivePokemon *arg0);
void func_84123EB0(ActivePokemon *arg0);
void BattleAnim_InitMovementByType(ActivePokemon *arg0, s32 arg1);
void BattleAnim_UpdateMovementByType(ActivePokemon *arg0, s32 arg1);
void func_841242C0(void);
void func_841242C8(ActivePokemon *arg0);
void func_841242D0(ActivePokemon *arg0);
void func_841242D8(void);
void Battle_ApplyAccuracyEvasionStages(u8 *accuracy, u8 accuracy_stage, u8 evasion_stage);
u8 Audio_LookupScaledRatio_fragment79(u16 numerator, u16 denominator);
void func_84124594(u8 arg0);
void func_84124768(u8 arg0);
void func_841248DC(u8 arg0);
void func_84124954(u8 arg0);
void func_841249D8(u8 arg0);
void func_84124A14(u8 arg0);
void func_84124A7C(void);
void func_84124BA0(u8 arg0);
void func_84124C10(u8 arg0);
void func_84124CC4(u8 arg0, s32 arg1, s32 arg2);
void Battle_SeedRandomByteBuffer(u32 seed);
u8 func_84125080(void);
u8 func_84125158(u8 arg0);
u8 func_84125170(void);
s32 func_8412517C(u8 arg0);
u8 func_841251B0(u8 arg0);
s32 func_84125200(u8 arg0);
void func_841253F4(void);
void func_84125484(u8 arg0);
void func_841254E0(void);
void func_841255AC(u8 *arg0, u16 arg1, u8 arg2);
void func_841256E0(u8 arg0, u8 arg1);
void func_841259D4(u8 arg0);
s32 func_84125AB8(u8 arg0);
s32 func_84125C68(u8 arg0, u8 arg1);
void BattleStats_ApplyGuardedStageChange(u8 side, u8 stat, u8 amount, u8 lower);
void func_84125EC0(u8 arg0, u8 arg1, u8 arg2, u8 arg3);
s32 func_841260D4(u8 arg0, u8 arg1, u8 arg2);
void func_84126200(u8 arg0);
s32 func_84126374(void);
s32 func_841263D8(u8 arg0, u8 arg1);
s32 BattleMove_IsSleepTalkEffectExcluded(u8 move);
void func_841264F0(u8 arg0);
s32 func_84126568(u8 arg0);
void func_841265D4(void);
void func_841265EC(void);
void func_841266C4(void);
void func_841268A0(void);
void func_84126A64(void);
void func_84126A90(u8 arg0, u8 arg1, u8 arg2);
void func_84126B1C(u8 arg0, u8 arg1, u8 arg2);
void BattleMove_ResolveSelectedMoves(void);
s32 func_84126E88(u16 dvs);
s32 func_84126EDC(u16 arg0);
s32 func_84126F2C(u8 arg0, u16 arg1);
s32 func_84127140(u8 a);
void BattleTurn_CheckMoveStatus(void);
void BattleMove_AnnounceUse(void);
void func_84127B00(void);
void BattleDamage_RollCriticalHit(void);
void BattleDamage_PrepareAttackDefense(void);
void BattleDamage_ApplyTypeAndWeather(void);
void func_84128298(void);
s32 func_84128354(void);
s32 func_841283FC(void);
void func_84128438(void);
void func_841284A4(void);
void BattleCommand_008(void);
void func_841288DC(void);
void func_84128954(void);
void func_84128B04(void);
void func_84128B4C(void);
void func_84128CB8(void);
void BattleCommand_014(void);
void BattleEffect_ApplySleep(void);
void func_84129180(void);
void func_841292C4(void);
void BattleCommand_018(void);
void BattleCommand_019(void);
void BattleCommand_020(void);
void func_84129A80(void);
void func_84129B60(void);
void func_84129B60_padding1(void);
s32 func_84129D3C(void);
void BattleAnim_Table_84185F10_000(void);
void func_84129E84(void);
void func_8412A028(void);
void BattleAnim_Table_84185F10_003(void);
s32 func_8412A200(u8 arg0);
void BattleAnim_Table_84185F10_004(void);
void func_8412A454(void);
void BattleAnim_Table_84185F10_006(void);
void BattleCommand_031(void);
void BattleAnim_Table_84185F10_008(void);
void BattleAnim_Table_84185F10_009(void);
void BattleAnim_Table_84185F10_010(void);
void BattleCommand_035(void);
void BattleEffect_ApplySecondaryConfusion(void);
void func_8412AFE0(void);
void func_8412B1D4(void);
void BattleAnim_Table_84185F10_015(void);
void BattleCommand_040(void);
void BattleCommand_041(void);
void func_8412BB9C(void);
s32 func_8412BD3C(void);
void func_8412BDF0(void);
s32 func_8412BF4C(u8 arg0);
void BattleAnim_Table_84185F10_021(void);
void func_8412C0AC(void);
void BattleAnim_Table_84185F10_023(void);
void BattleCommand_048(void);
void func_8412C47C(void);
void BattleAnim_Table_84185F10_026(void);
void BattleAnim_Table_84185F10_027(void);
void BattleAnim_Table_84185F10_028(void);
void BattleAnim_Table_84185F10_029(void);
void BattleDamage_ApplySpecialFormula(void);
void BattleAnim_Table_84185F10_031(void);
void BattleEffect_ApplyEncore(void);
void BattleEffect_ApplyPainSplit(void);
void BattleAnim_Table_84185F10_034(void);
s32 func_8412CFE4(u8 arg0, u8 arg1);
void BattleAnim_Table_84185F10_035(void);
void BattleAnim_Table_84185F10_036(void);
void BattleAnim_Table_84185F10_037(void);
void BattleAnim_Table_84185F10_038(void);
s32 BattleMove_HasSleepTalkChoice(void);
s32 BattleMove_IsSleepTalkSlotEligible(u8 slot);
void func_8412D53C(void);
void BattleAnim_Table_84185F10_040(void);
void func_8412D6C0(void);
void BattleAnim_Table_84185F10_042(void);
void BattleEffect_ClearPartyStatus(void);
void BattleAnim_Table_84185F10_044(void);
void BattleAnim_Table_84185F10_045(void);
void BattleAnim_Table_84185F10_046(void);
void func_8412DC20(void);
void BattleAnim_Table_84185F10_048(void);
void BattleCommand_073(void);
void BattleCommand_NoOp074(void);
void BattleCommand_075(void);
s32 func_8412E220(void);
void BattleAnim_Table_84185FDC_001(void);
void BattleAnim_Table_84185FDC_002(void);
void func_8412E420(void);
void BattleCommand_079(void);
void BattleCommand_080(void);
void BattleAnim_Table_84185FDC_006(void);
void BattleAnim_Table_84185FDC_007(void);
void BattleCommand_083(void);
void BattleCommand_NoOp084(void);
void BattleAnim_Table_84186004_000(void);
s32 func_8412EA28(void);
void func_8412EB10(void);
void BattleAnim_Table_84186004_002(void);
void BattleEffect_ApplyPresent(void);
void BattleDamage_AccumulateBaseDamage(void);
void BattleAnim_Table_84186004_005(void);
void BattleAnim_Table_84186004_006(void);
void BattleAnim_Table_84186004_007(void);
void func_8412F170(void);
void BattleAnim_Table_84186004_009(void);
void BattleAnim_Table_84186004_010(void);
void func_8412F39C(void);
void BattleEffect_HealByWeather(void);
void BattleAnim_Table_84186004_012(void);
void BattleAnim_Table_84186004_013(void);
void BattleAnim_Table_84186004_014(void);
void BattleAnim_Table_84186004_015(void);
void BattleAnim_Table_84186004_016(void);
void BattleAnim_Table_84186004_017(void);
void BattleAnim_Table_84186004_046(void);
void func_8412FD24(void);
void BattleAnim_Table_84186004_048(void);
void func_8412FF80(void);
void BattleAnim_Table_84186004_050(void);
void func_841300D0(void);
void BattleAnim_Table_84186004_052(void);
void BattleAnim_Table_84186004_053(void);
void func_84130380(void);
void BattleAnim_Table_84186004_056(void);
void BattleAnim_Table_84186004_057(void);
void BattleAnim_Table_84186004_058(void);
void BattleAnim_Table_84186004_059(void);
void func_841306AC(void);
void BattleAnim_Table_84186004_061(void);
void BattleAnim_Table_84186004_062(void);
void BattleAnim_Table_84186004_063(void);
void BattleAnim_Table_84186004_064(void);
void BattleCommand_150(void);
void func_84130A74(void);
void BattleAnim_Table_84186004_067(void);
void BattleAnim_Table_84186004_068(void);
void BattleAnim_Table_84186004_069(void);
void BattleAnim_Table_84186004_070(void);
void BattleAnim_Table_84186004_071(void);
void BattleAnim_Table_84186004_072(void);
void BattleAnim_Table_84186004_073(void);
void BattleAnim_Table_84186004_075(void);
void BattleAnim_Table_84186004_076(void);
void BattleAnim_Table_84186004_078(void);
void func_84131174(void);
void BattleAnim_Table_84186004_080(void);
void BattleAnim_Table_84186004_081(void);
void BattleAnim_Table_84186004_082(void);
void BattleCommand_RunSequence(void);
void func_84131760(void);
s32 Battle_ApplyResidualStatusDamage(u8 side);
s32 func_8413202C(void);
s32 func_8413207C(void);
s32 Battle_SelectTurnOrder(void);
void func_84132300(void);
void Battle_ResolveFutureSight(void);
void func_841324EC(void);
void Battle_ApplyTrappingDamage(void);
void func_8413293C(void);
void func_84132A94(void);
void Battle_ProcessPpRestoringHeldItems(void);
void func_84132D44(void);
void func_84132E40(void);
void func_84132F34(void);
void func_841330B4(void);
void Battle_ProcessLowHpHeldItems(void);
void func_841331F8(void);
s32 func_84133304(u8 arg0);
void func_84133440(void);
void func_84133984(u8 arg0, u8 arg1);
void func_84133ACC(u8 arg0);
s32 func_84134018(u8 arg0);
u8 func_84134098(u8 arg0);
void func_84134170(u8 arg0);
void func_841341D8(void);
void func_8413425C(void);
void func_841343FC(void);
void func_841347A0(void *arg0);
void func_841348C0(void);
void func_84134920(void);
void func_84134944(void);
s32 func_84134968(void);
void Display_QueueFramebufferRequest_fragment79(OSMesg arg0);
s32 func_841349C0(f32 arg0);
s32 func_84134A10(u16 arg0, s16 *arg1, u16 *arg2);
s32 func_84134D04(void);
void func_84134D28(u8 arg0, u8 arg1);
void func_84134E7C(u8 arg0, u8 arg1);
void func_84134EC8(u8 arg0);
void func_84134F0C(u8 arg0, u8 arg1);
void func_84134F50(u8 *arg0, u8 arg1, u8 arg2);
void func_84134FC0(u8 *arg0, u8 arg1, u8 arg2);
void func_84135068(u8 arg0, u8 arg1);
void func_841350AC(u8 arg0, u8 arg1, u8 arg2);
void func_84135284(u8 arg0, u8 arg1);
void func_841352DC(u8 arg0);
void func_841352DC_padding1(void);
void func_841352DC_padding2(void);
void func_84135338(u8 arg0);
s32 func_84135700(void);
s32 func_8413573C(void);
void func_84135808(u8 *arg0);
void func_8413584C(u8 arg0);
void func_84135998(void);
void func_841359D0(void);
void func_84135B8C(u8 arg0, u16 arg1);
void func_84135C78(u8 arg0, s16 arg1, u16 arg2, u16 arg3);
void func_84135CD4(u8 arg0, s16 arg1, u16 arg2, u16 arg3);
s32 func_84135D3C(u8 *arg0, u8 *arg1);
s32 func_84135DD8(u8 arg0, u8 arg1, u8 arg2);
u8 * func_84135E4C(u8 arg0, u8 arg1, u8 arg2);
s32 func_84135F94(u8 *arg0);
s32 func_84136194(u8 arg0, u8 arg1, s16 arg2, u16 arg3, u8 arg4, u8 arg5);
s32 func_84136294(u8 arg0, u8 arg1);
void func_841362C8(u8 arg0);
void func_84136354(u8 arg0);
void func_84136564(void);
void func_84136720(u8 arg0, u8 arg1, s16 arg2);
void func_84136C48(u8 arg0, u8 arg1, s32 arg2, u16 arg3);
void BattleRecord_AdvanceWriteSlot(void);
void func_84136D84(void);
void BattleSnapshot_AdvanceSideChanges(void);
void func_84137404(u8 arg0, u16 arg1);
void func_841374D0(void *arg0);
void func_8413753C(void *arg0);
void func_84137648(void);
void func_841376B0(void *arg0);
s32 func_8413771C(void);
void BattleSnapshot_UpdateDisplay(void);
void BattleSnapshot_ApplySideChanges(u8 *arg0);
void func_84137BD4(void);
void func_84137CA4(void);
void func_84137D04(u8 arg0);
void func_84137DB8(void);
void func_84137ED4(u8 arg0);
void func_84138364(u8 arg0);
void func_841385A8(u8 arg0, u8 arg1);
void func_84138658(void);
s32 func_8413882C(u8 arg0, u8 arg1);
void func_8413A340(u8 arg0);
void func_8413A8C4(u8 arg0);
void func_8413AB2C(u8 arg0, u8 arg1, s8 arg2, u8 arg3);
void func_8413AD98(u8 arg0, u8 arg1, u8 arg2);
void func_8413B08C(u8 arg0, volatile u8 arg1);
void func_8413B254(u8 arg0);
void func_8413BBEC(s32 arg0);
void func_8413BD94(u8 arg0);
void func_8413BE84(s32 arg0);
void func_8413BF58(s32 arg0);
void func_8413C0A4(u8 arg0);
void func_8413C18C(u8 arg0);
void func_8413C3A8(void);
void func_8413C500(void);
void func_8413C7C0(void);
void Battle_UpdatePhase(void);
u8 * func_8413D254(void);
u8 * func_8413D260(void);
void func_8413D37C(void);
void func_8413D6D4(u8 *arg0, u8 *arg1);
void Battle_InitializeSideDisplayStates(void);
void BattleSnapshot_InitializeBuffer(void);
u8 func_8413E2EC(s32 arg0, u8 *arg1);
void func_8413E63C(u16 arg0, u16 arg1, u16 arg2, u16 arg3);
void func_8413E6B8(u8 arg0, u8 arg1, u8 arg2, u8 arg3);
void func_8413E728(u8 arg0);
void func_8413E7A8(u8 arg0);
void func_8413E8DC(void);
void func_8413EDCC(void);
void BattleUi_DrawTexturedBorder(s16 x, s16 y, u16 width, u16 height);
void func_8413F034(void);
void func_8413F060(s16 arg0, s16 arg1, u16 arg2, u16 arg3);
void func_8413F1F8(void);
void func_8413F224(s16 arg0, s16 arg1);
void func_8413F27C(void);
void func_8413F2A8(s16 arg0, s16 arg1);
void func_8413F300(void);
void func_8413F6C0(s16 arg0, s16 arg1, u16 arg3);
void func_8413F700(s16 arg0, s16 arg1);
void func_8413F73C(s16 arg0, s16 arg1);
void func_8413F778(s16 arg0, s16 arg1);
void func_8413F7B4(s16 arg0, s16 arg1);
void func_8413F7F0(s16 arg0, s16 arg1);
void func_8413F82C(void);
void func_8413F988(u16 arg0, u16 arg1);
void func_8413FA34(void);
void func_8413FA60(s16 arg0, s16 arg1);
void func_8413FAB8(void);
void func_8413FAE4(s16 arg0, s16 arg1);
void func_8413FB3C(s16 arg0, s16 arg1);
void func_8413FB80(s16 arg0, s16 arg1);
void func_8413FDB0(void *arg0);
void func_84140270(void *arg0);
void func_841402FC(void *arg0);
void func_84140474(void *arg0);
void func_84140690(void *arg0);
void func_84140B64(void *arg0);
void func_84140C8C(void *arg0);
void func_84140CFC(void *arg0);
void func_84140D68(u8 *arg0);
void func_84140F1C(void *arg0);
void func_84140F98(void *arg0);
void func_84141020(void *arg0);
void func_841410A0(void *arg0);
void func_8414111C(u8 *arg0);
void func_84141278(void *arg0);
void func_84141538(u8 *arg0);
void func_84141768(void *arg0);
void func_841420A4(void *arg0);
void func_8414216C(u8 *arg0);
void func_841427DC(u8 *state);
void func_84142DCC(void *arg0);
void func_84142E44(void *arg0);
void func_84142EB0(void *arg0);
void func_84142F0C(u8 *arg0);
void func_841430D0(u8 *arg0);
void func_8414327C(u8 *arg0);
void BattlePanel_DrawPartyLevelHpColumns(u8 *state);
void BattlePanel_DrawSelectedLevelHpAndPp(u8 *state);
void func_84143BF4(void *arg0);
void func_84143CF0(void *arg0);
void func_84143D8C(u8 *arg0);
void BattleUi_DrawNameLabel(u16 x, u16 y, u8 kind, u16 id, char *name);
void func_84143FF4(void *arg0);
void func_841440B4(void *arg0);
void BattleUi_DrawNameRow(void *row);
void func_84144A00(void *arg0);
void func_84144A90(void *arg0);
void func_84144B98(void *arg0);
void func_84144BF4(void *arg0);
void func_84144C88(void *arg0);
void BattlePanel_DrawVerticalBorders(u8 *state);
void BattlePanel_DrawColumnAndRowBorders(u8 *state);
void BattlePanel_DrawGridBorders(u8 *state);
void func_84145744(void *arg0);
void func_841457C4(void *arg0);
void func_84145B24(void);
void func_84145B2C(void *arg0);
void func_8414640C(u8 *arg0);
void func_84146450(u8 *arg0);
void func_84146494(u8 *arg0);
void func_841464D8(u8 *arg0);
void func_84146504(u8 *arg0, u8 arg1);
void func_84146540(u8 *arg0);
void func_841465CC(u8 *arg0);
void func_84146610(u8 *arg0);
void func_841466B0(void *arg0);
void func_84146704(u8 *arg0);
void func_84146748(u8 *arg0);
void func_841467D4(u8 *arg0);
void func_84146808(u8 *arg0);
void func_84146884(u8 *arg0);
void func_841469BC(u8 *arg0);
void func_84146A00(u8 *arg0);
void func_84146A34(u8 *arg0);
void func_84146A74(u8 *arg0);
void func_84146AB8(u8 *arg0);
void func_84146AD4(u8 *arg0);
void func_84146AF0(u8 *arg0);
void func_84146CF8(u8 *arg0);
void func_84146D38(u8 *arg0);
void func_84146D98(u8 *arg0, u8 *arg1);
void func_8414760C(void *arg0, s16 arg1, u8 arg2, s16 arg3);
void func_84147A9C(void *arg0);
void func_84147B20(void *arg0);
void func_84147BA4(u8 *arg0);
void func_84147C9C(u8 *arg0);
void func_84147E50(u8 *arg0);
void func_84147FF4(u8 *arg0);
void func_84148054(void *arg0);
void func_841480C0(u8 *arg0);
void func_84148128(u8 *arg0);
void func_841481BC(void *arg0);
void func_84148410(void);
void func_84148610(void);
void func_84148680(void);
s32 func_841486B0(u8 arg0, u8 arg1);
void func_841487A8(u8 *arg0);
void func_84148A4C(u8 *arg0);
void func_84148AC8(u8 *arg0);
void func_84148B40(u8 *arg0);
u8 func_84148BB4(u8 arg0);
u8 * func_841493DC(void);
u8 func_841493E8(void);
void func_84149400(void);
u8 func_84149424(void);
void func_84149430(Fragment79DamageContext *arg0);
void MoveDamage_ComputeBase_fragment79(void *arg0);
void func_841496C0(u8 *arg0);
void func_8414978C(u8 *arg0);
void func_841497E8(void *arg0);
void func_84149928(void *arg0);
void func_84149A50(void *arg0);
void func_84149AC8(void *arg0);
void func_84149C70(void *arg0);
void func_84149D0C(void *arg0);
u8 func_84149E58(u8 *arg0);
s32 func_84149EC8(u8 *arg0);
void func_84149EC8_padding(void);
u8 func_84149F30(u8 *arg0);
void func_84149F74(u8 *arg0);
void func_84149FB8(u8 *arg0);
void func_8414A0C8(u8 *arg0);
void func_8414A144(u8 *arg0);
u8 func_8414A240(void);
u8 func_8414A24C(void);
u8 func_8414A264(void);
u8 func_8414A288(void);
u8 func_8414A294(void);
u8 func_8414A2A0(void);
u8 func_8414A2AC(void);
u8 func_8414A2B8(void);
u8 func_8414A2C4(void);
u8 func_8414A2D0(void);
void func_8414A2F0(u8 arg0, volatile u8 arg1);
void func_8414A3E8(void);
void func_8414B73C(void);
s32 func_8414B7BC(u8 side);
s32 func_8414B878(u8 side);
s32 func_8414B958(u8 arg0);
void func_8414B9D0(void);
void func_8414BDA0(void);
void func_8414BEB0(void);
void func_8414BEE8(void);
u8 func_8414C3BC(void);
void func_8414C4AC(void);
s32 func_8414C7D4(u8 arg0);
s32 func_8414C858(u8 *arg0);
u8 * func_8414C98C(u8 *record);
void func_8414CA00(s32 arg0, u8 arg1, u8 arg2);
void BattleEffects_PlanCalculatedRecovery(void *state, u8 side, u8 move);
void func_8414CB10(void *arg0, u8 arg1, u8 arg2);
void func_8414CB74(u8 *arg0, u8 arg1, u8 arg2);
void func_8414CD18(void *state, u8 side, u8 move);
void func_8414CDB8(u8 *arg0, u8 arg1, u8 arg2);
void BattleEffects_PlanSharedHP(void *state, u8 side);
void func_8414CEE0(s32 arg0, u8 arg1, u8 arg2);
void func_8414CF74(s32 arg0, u8 arg1, u8 arg2);
void func_8414D008(void *state, u8 side, u8 move);
s32 func_8414D680(u8 arg0, u8 arg1);
void BattleEffects_CopyOpposingMove(void *state);
void func_8414D9B8(void *state);
void func_8414DA70(void *state);
void func_8414DD94(void *state);
void BattleEffects_SetOpposingAmountFromHP(void *state);
void func_8414E2A8(u8 *arg0, u8 arg1, s32 arg2);
void BattleEffects_ClearInsufficientAmount(void *state);
void BattleEffects_DoubleConditionalScale(void *state);
void func_8414E760(s32 arg0);
void BattleEffects_DoubleScaleForIncomingAmount(void *state);
void BattleEffects_HalveAmountsForStatus(void *state);
void func_8414EE20(u8 *arg0, u8 arg1);
void func_8414EE88(u8 *arg0);
void func_8414EFD0(u8 *arg0);
void func_8414EFF0(u8 *arg0);
void func_8414F260(void);
void func_8414F268(void *arg0);
void func_8414F2F4(void *arg0);
void func_8414F3FC(void *arg0);
void func_8414F5F0(void *arg0);
void func_8414F618(void *arg0);
void func_8414F668(u8 *arg0);
void func_8414F6D0(void *arg0);
void func_8414F748(void *arg0);
void func_8414F894(s32 arg0);
void func_8414F8B4(s32 arg0);
void func_8414F93C(void *arg0);
void func_8414FA3C(void *arg0);
void func_8414FB24(u8 *arg0);
void BattlePlan_UpdateMoveAccuracy(u8 *plan, u8 side);
void BattlePlan_ScoreSleep(void *plan, u8 side, u8 chance);
void BattlePlan_ScorePoison(u8 *plan, u8 side, u8 move, u8 chance);
void BattlePlan_ScoreBurn(void *plan, u8 side, u8 move, u8 chance);
void BattlePlan_ScoreFreeze(void *plan, u8 side, u8 move, u8 chance);
void BattlePlan_ScoreParalysis(void *plan, u8 side, u8 move, u8 chance);
void BattlePlan_ScoreHaze(u8 *plan, u8 side);
void BattlePlan_AddRampageBonus(u8 *plan, u8 side);
void func_8415132C(void *arg0, u8 arg1);
s32 func_84151498(u8 *arg0);
u8 BattlePlan_CountResistingMoveSlots(u8 side, u8 target_type);
void BattlePlan_AddConversionBonus(u8 *plan, u8 side);
void BattlePlan_AddFlinchBonus(u8 *plan, u8 side, u8 chance);
void func_8415178C(void *arg0, u8 arg1, u8 arg2);
void func_84151838(void *arg0, u8 arg1);
void func_841518D0(void *arg0, u8 arg1, u8 arg2);
void func_84151940(void *arg0, u8 arg1);
void func_84151A5C(void *arg0, u8 arg1);
void func_84151AF4(void *arg0, u8 arg1);
void func_84151CD8(void *arg0, u8 arg1);
void func_84151D3C(void *arg0, u8 arg1);
void func_84151DD4(void *arg0, u8 arg1);
void BattlePlan_AddMimicBonus(u8 *plan, u8 side);
void func_84151F20(void *arg0, u8 arg1);
void BattlePlan_AddLeechSeedBonus(u8 *plan, u8 side);
void func_84152088(void *arg0, u8 arg1);
void func_84152140(void *arg0, u8 arg1);
void func_8415220C(void *arg0, u8 arg1);
void func_84152308(void *arg0, u8 arg1);
void func_841523BC(void *arg0, u8 arg1);
void func_84152408(void *arg0, u8 arg1);
void BattlePlan_AddHealBellBonus(u8 *plan, u8 side);
void BattlePlan_AddStealableItemBonus(u8 *plan, u8 side);
void func_841526CC(void *arg0, u8 arg1);
void func_841528C4(void *arg0, u8 arg1);
void BattlePlan_ScoreCurse(u8 *plan, u8 side);
void func_84152C34(void *arg0, u8 arg1);
s32 BattlePlan_HasOnlyNormalOrFightingMoves(u8 *state);
u8 BattlePlan_CountHitObstacles(u8 side);
void BattlePlan_AddHitObstacleBonus(u8 *plan, u8 side);
void BattlePlan_AddPerishSongBonus(u8 *plan, u8 side);
void BattlePlan_AddSandstormBonus(u8 *plan, u8 side);
void BattlePlan_ScoreEndure(u8 *plan, u8 side);
void func_84153304(s32 arg0, u8 arg1, u8 arg2);
void func_8415335C(void *arg0, u8 arg1);
void func_84153454(void *arg0, u8 arg1);
void BattlePlan_AddBatonPassBonus(u8 *plan, u8 side);
u8 func_84153718(u8 arg0);
void BattlePlan_AddConditionCountBonus(u8 *state, u8 side);
void BattlePlan_AddRainDanceBonus(u8 *plan, u8 side);
void BattlePlan_AddSunnyDayBonus(u8 *plan, u8 side);
s32 BattlePlan_HasUnfavorableStages(u8 *plan, u8 side);
void BattlePlan_AddPsychUpBonus(u8 *plan, u8 side);
void func_841548CC(u8 arg0);
void func_84154AD4(void);
u8 * func_84154B0C(void);
u8 func_84154B18(void);
void func_84154DF8(u8 *arg0, u8 arg1, u8 arg2);
void BattleState_PushSnapshot(void);
void func_84155A1C(void);
void BattleMoveState_RecordMoveAgainstSlot(u8 side, u8 selected, u8 opposing, u8 move);
void BattleMoveState_ApplySelectedMoveEffects(u8 side, u8 move);
u8 func_84155D5C(u8 arg0, u8 arg1, u8 arg2);
void BattleMoveState_RefreshSelectedMoves(u8 side);
void BattleMoveState_CopyPartyStatToRecord(u8 side, u8 slot, u8 stat);
void func_84156510(void);
u8 * func_8415655C(u8 arg0);
void func_8415680C(void);
void func_84156814(void);
void func_84156820(void);
void func_84156820_padding(void);
void func_84156820_padding2(void);
s32 func_84156860(void);
s32 func_84156868(void);
void func_84156870(void);
void func_84156870_padding(void);
void func_84156880(void);
void BattleAnim_EffectTertiaryOwnerBonePosition();
void BattleAnim_EffectSecondaryOwnerBonePosition(s32 arg0);
f32 BattleAnim_EffectTertiaryOwnerModelScale(void);
f32 BattleAnim_EffectSecondaryOwnerModelScale(void);
f32 func_84156940(void);
void func_84156960(void);
void func_84156980(s32 arg0);
f32 func_841569A0(void);
void func_841569C0(s32 arg0);
void BattleAnim_CalcVectorAtToDm(f32* arg0, f32* arg1, f32* arg2, f32* arg3, f32* arg4, f32* arg5);
void BattleAnim_CalcVectorAtToDm2(f32* arg0, f32* arg1, f32* arg2, f32* arg3, f32* arg4, f32* arg5);
void BattleAnim_ResetSharedEffectMatrix(void);
void BattleAnim_StartEffect34TerrainGrid_Init(void);
void func_84156C40(void);
void func_84156C60(void);
void func_84156CB4(void);
s32 func_84156CBC(void);
void func_84156CC4(void);
void BattleAnim_StartEffect19Radial20_EmitVariantD(void);
void func_84156E58(void);
s32 func_84156E8C(void);
void func_84156EFC(void);
void func_84156F50(void);
void func_84156FC8(void);
void func_84156FE8(void);
void func_8415703C(void);
void func_841570B4(void);
void func_841570D4(void);
void BattleAnim_StartEffect7TexturedRibbonSheet_Emit(void);
void BattleAnim_StartEffect7TexturedRibbonSheet_Init(void);
s32 BattleAnim_StartEffect7TexturedRibbonSheet_Update(void);
void BattleAnim_StartEffect7TexturedRibbonSheet_Draw(void);
void BattleAnim_StartEffect33Radial20_Emit(void);
void BattleAnim_StartEffect33Radial20_Init(void);
s32 BattleAnim_StartEffect33Radial20_Update(void);
void BattleAnim_StartEffect33Radial20_Draw(void);
void BattleAnim_EndEffect32Radial20_Init(void);
void func_841576CC(void);
void BattleAnim_EndEffect32Radial20_Draw(void);
void BattleAnim_EndEffect33Radial20_Init(void);
void func_841577B8(void);
void BattleAnim_EndEffect33Radial20_Draw(void);
void BattleAnim_StartEffect98Radial20_EmitVariantD(void);
void BattleAnim_StartEffect98Radial20_Init(void);
s32 BattleAnim_StartEffect98Radial20_Update(void);
void BattleAnim_StartEffect98Radial20_Draw(void);
void BattleAnim_StartEffect11Trail50Alt_Init(void);
s32 BattleAnim_StartEffect11Trail50Alt_Update(void);
void func_84157C58(void);
void BattleAnim_StartEffect57Trail50_Init(void);
s32 BattleAnim_StartEffect57Trail50_Update(void);
void func_84157E58(void);
void BattleAnim_StartEffect42Trail40_Init(void);
void BattleAnim_StartEffect42Trail40_Update(void);
void BattleAnim_StartEffect42Trail40_Draw(void);
void BattleAnim_StartEffect43Trail40Variant_Init(void);
void BattleAnim_StartEffect43Trail40Variant_Update(void);
void BattleAnim_StartEffect43Trail40Variant_Draw(void);
void BattleAnim_StartEffect44Trail40GridAlt_Init(void);
void BattleAnim_StartEffect44Trail40GridAlt_Update(void);
void BattleAnim_StartEffect44Trail40GridAlt_Draw(void);
void BattleAnim_StartEffect45FourStreamTrail_Init(void);
s32 func_841580C8(void);
void BattleAnim_StartEffect45FourStreamTrail_Draw(void);
void BattleAnim_StartEffect62OwnerLinkedFourStream_Init(void);
s32 BattleAnim_StartEffect62OwnerLinkedFourStream_Update(void);
void BattleAnim_StartEffect62OwnerLinkedFourStream_Draw(void);
void BattleAnim_StartEffect67OwnerAnchoredFourStream_Init(void);
s32 BattleAnim_StartEffect67OwnerAnchoredFourStream_Update(void);
void BattleAnim_StartEffect67OwnerAnchoredFourStream_Draw(void);
void BattleAnim_StartEffect78Radial20_EmitVariantA(void);
void BattleAnim_StartEffect78Radial20_Init(void);
s32 BattleAnim_StartEffect78Radial20_Update(void);
void BattleAnim_StartEffect78Radial20_Draw(void);
void BattleAnim_StartEffect26DoubleTextureTrail_Emit(void);
void BattleAnim_StartEffect26DoubleTextureTrail_Init(void);
void BattleAnim_StartEffect26DoubleTextureTrail_Update(void);
void BattleAnim_StartEffect26DoubleTextureTrail_Draw(void);
void BattleAnim_StartEffect47SixSlotTrail_Emit(void);
void BattleAnim_StartEffect47SixSlotTrail_Init(void);
s32 BattleAnim_StartEffect47SixSlotTrail_Update(void);
void BattleAnim_StartEffect47SixSlotTrail_Draw(void);
void BattleAnim_StartEffect4DoubleTextureTrail_Emit(void);
void BattleAnim_StartEffect4DoubleTextureTrail_Init(void);
void BattleAnim_StartEffect4DoubleTextureTrail_Update(void);
void BattleAnim_StartEffect4DoubleTextureTrail_Draw(void);
void BattleAnim_StartEffect77DoubleTextureTrail_Emit(void);
void BattleAnim_StartEffect77DoubleTextureTrail_Init(void);
void BattleAnim_StartEffect77DoubleTextureTrail_Update(void);
void BattleAnim_StartEffect77DoubleTextureTrail_Draw(void);
void BattleAnim_StartEffect70DoubleTextureTrail_Emit(void);
void BattleAnim_StartEffect70DoubleTextureTrail_Init(void);
void BattleAnim_StartEffect70DoubleTextureTrail_Update(void);
void BattleAnim_StartEffect70DoubleTextureTrail_Draw(void);
void BattleAnim_StartEffect39CombinedTrail_EmitDoubleTexture(void);
void BattleAnim_StartEffect39CombinedTrail_EmitSixSlot(void);
void BattleAnim_StartEffect39CombinedTrail_Init(void);
void BattleAnim_StartEffect39CombinedTrail_Update(void);
void BattleAnim_StartEffect39CombinedTrail_Draw(void);
void BattleAnim_BuildTerrainCameraBounds(void *output);
s32 func_8415A364(void);
void BattleAnim_SetTerrainGridPointValue(u8 value);
void BattleAnim_UpdateTerrainGrid(void);
Gfx * func_8415ADE0(Gfx *gfx);
void Strip400_Initialize(f32 x, f32 y, f32 z, f32 scale, u8 r, u8 g, u8 b, u8 er, u8 eg, u8 eb);
f32 func_8415BCD8(void);
s32 Strip400_Update(s32 alternate_anchor);
Gfx * Strip400_Draw(Gfx *display_list);
void func_8415C530(void);
void Radial20_StartStraight(f32 x, f32 y, f32 z, f32 vx, f32 vy, f32 vz, s16 type, u8 r, u8 g, u8 b, u8 alpha, f32 field_18, f32 scale, f32 field_14, s16 duration);
void Radial20_RotateVertexOffset(f32 arg0, f32 *arg1, f32 *arg2, f32 arg3, f32 arg4, f32 arg5, f32 arg6);
void Radial20_UpdateNodes(Fragment79RadialState *state);
s32 func_8415DAE4(void);
Gfx * Radial20_Draw(Gfx *display_list);
void RippleGrid16_Initialize(s16 duration);
void RippleGrid16_RecomputeNormal(s32 row, s32 column);
void RippleGrid16_FillVertex(Fragment79GridNode* node, Vtx* vertex);
s32 RippleGrid16_Update(void);
void RippleGrid16_BuildViewMatrix(void);
Gfx* RippleGrid16_Draw(Gfx* display_list);
void PhaseGrid16_Initialize(s16 duration);
void PhaseGrid16_FillVertex(Fragment79PhaseGridNode* node, Vtx* vertex);
s32 PhaseGrid16_Update(void);
void PhaseGrid16_BuildViewMatrix(void);
Gfx* PhaseGrid16_Draw(Gfx* display_list);
void FlatGrid16_Initialize(s16 duration);
void FlatGrid16_FillVertex(Fragment79GridNode* node, Vtx* vertex);
s32 FlatGrid16_Update(void);
void FlatGrid16_BuildViewMatrix(void);
Gfx* FlatGrid16_Draw(Gfx* display_list);
void TexturedRibbonSheet_Init(void);
void TexturedRibbonSheet_Update(f32 arg0, f32 *arg1, f32 arg2);
s32 TexturedRibbonSheet_IsComplete(void);
Gfx* TexturedRibbonSheet_Draw(Gfx* display_list);
void FourStreamTrail_Init(void);
void FourStreamTrail_Update(f32 arg0, f32 *arg1, f32 arg2, f32 arg3);
void FourStreamTrail_UpdateNodeChain(TrailStream *arg0);
s32 FourStreamTrail_IsComplete(void);
Gfx* FourStreamTrail_Draw(Gfx* arg0);
void OwnerLinkedFourStream_Init(void);
void OwnerLinkedFourStream_Update(f32 arg0, f32 *arg1, f32 arg2);
void OwnerLinkedFourStream_UpdateNodeChain(OwnerTrailStream *arg0);
s32 OwnerLinkedFourStream_IsComplete(void);
void OwnerAnchoredFourStream_Init(void);
void OwnerAnchoredFourStream_Update(f32 arg0, f32 *arg1, f32 arg2);
void OwnerAnchoredFourStream_UpdateNodeChain(u8 *data);
s32 func_84165C2C(void);
void TrailEffectPool_Init(void);
void func_8416654C(f32 arg0, f32 *arg1, f32 arg2);
void func_841665D4(TrailPoolRecord *arg0);
s32 TrailEffectPool_IsComplete(void);
void DoubleTextureTrail_InitPool(void);
void DoubleTextureTrail_RotateVertexOffset(f32 arg0, f32 *arg1, f32 arg2);
s32 DoubleTextureTrail_UpdateAll(void);
Gfx* DoubleTextureTrail_DrawAll(Gfx* gfx);
void BattleAnim_SixSlotTrail_ResetPool(void);
void BattleAnim_SixSlotTrail_ComputeRotatedOffset(f32 arg0, f32* arg1, f32* arg2, f32 arg3, f32 arg4, f32 arg5, f32 arg6);
s32 BattleAnim_SixSlotTrail_UpdateAll(void);
Gfx * BattleAnim_SixSlotTrail_DrawSegments(Gfx *arg0, Func84169214State *arg1);
void func_84169B80(void);
s16 AuxiliaryEffect_Alloc(void);
void AuxiliaryEffect_Update(s16 arg0);
Gfx* AuxiliaryEffect_DrawOne(Gfx* gfx, AuxiliaryEffectNode* node, Mtx* billboard_matrix);
void func_8416A140(void);
void func_8416A140_padding(void);
void * func_8416A150(void *arg0);
void func_8416A160(void);


s16 func_841005E0(s16 arg0, s16 arg1, s16 arg2, s16 arg3, s16 arg4);
void func_84102E84(u16 arg0, u8 *arg1);
extern void func_841031F4(u8 *record, void *arg1, void *matrix); // PORT: as defined in src/fragments/battle_engine/fragment79_36F8B0.c
extern void func_841032F0(u8 *record, void *matrix); // PORT: as defined in src/fragments/battle_engine/fragment79_36F8B0.c
void func_841035DC(s16 arg0);
// PORT: func_84103694 is declared by the port (merge)
void func_8410383C(MtxF* arg0, s16 arg1, s16 arg2, s16 arg3, f32 arg4);
void func_841038F4(MtxF* arg0, s16 arg1, s16 arg2, s16 arg3, f32 arg4);
void func_841039AC(s16 arg0, s16 arg1, s16 arg2, f32 arg3);
void func_841039F4(s16 arg0, s16 arg1, s16 arg2, f32 arg3);
void func_84103A3C(MtxF* arg0, Vec3f arg1, Vec3s arg2, f32 arg3);
void func_84103BCC(MtxF* arg0, Vec3f arg1, Vec3s arg2, f32 arg3);
void func_84103D2C(MtxF* arg0, Vec3f arg1, Vec3s arg2, f32 arg3, f32 arg4);
void ParticleGfx_BuildBillboardMatrix(MtxF* arg0, MtxF* arg1, Vec3f arg2, f32 arg3);
void ParticleGfx_BuildBillboardMatrixYScaled(MtxF* arg0, MtxF* arg1, Vec3f arg2, f32 arg3);
void ParticleGfx_BuildBillboardRotatedMatrix(MtxF* arg0, MtxF* arg1, Vec3f arg2, f32 arg3, s16 arg4);
void ParticleGfx_BuildBillboardRotatedMatrixYScaled(MtxF* arg0, MtxF* arg1, Vec3f arg2, f32 arg3, s16 arg4);
void func_841043AC(Vec3f arg0, Vec3s arg1, f32 arg2);
void func_84104428(Vec3f arg0, Vec3s arg1, f32 arg2);
void func_841048E0(u8 *arg0, s16 arg1);
Gfx * func_84104FB8(Gfx *gfx, s32 frame);
s32 func_841051D8(u16 arg0, u16 arg1);
extern void func_84103478(void *); // PORT: the port's declaration (merge)
extern s32 func_8410580C(s32 arg0, S1_unk_D_86002F34_00C *arg1, s32 arg2); // PORT: as defined in src/fragments/battle_engine/fragment79_3749B0.c
void BattleAnim_GetPointAlongCameraRay(u8 *arg0, f32 arg1);
void func_84105E20(u8 *arg0);
void func_841072BC(u8 *root, s32 mode, s32 updateFlag);
// PORT: func_8410874C is declared by the port (merge)
// PORT: func_841087B8 is declared by the port (merge)
// PORT: func_8410890C is declared by the port (merge)
void func_84109118(s32 arg0);
void func_84109394(void);
void func_841093E8(void);
void func_84109848(s32 arg0);
void func_84109884(s32 arg0);
void func_841098FC(Vec3f *arg0);
void func_84109B1C(s32 arg0);
u8 * func_84109B88(Vec3f position, u8 kind);
void func_84109BA4(u8 *particle, Vec3f position);
s32 func_8410A2C8(s32 arg0);
void func_8410A4EC(f32 arg0);
void Audio_SetChannelGroupCounts(u8 arg0, u8 arg1, u8 arg2, u8 arg3);
// PORT: func_8410AE50 is declared by the port (merge)
extern void func_8410AE8C(S1_unk_D_86002F34_00C *arg0, s16 arg1, s16 arg2, s16 arg3, s32 arg4); // PORT: as defined in src/fragments/battle_engine/fragment79_37A6E0.c
void func_8410B104(void);
extern void func_8410B35C(S1_unk_D_86002F34_00C *arg0, void *arg1, s16 arg2); // PORT: as defined in src/fragments/battle_engine/fragment79_37A6E0.c
extern void func_8410B420(S1_unk_D_86002F34_00C *arg0, ActivePokemon *arg1, s16 arg2); // PORT: as defined in src/fragments/battle_engine/fragment79_37A6E0.c
void func_8410B578(f32 arg0);
extern void func_8410B884(u8 *arg0, void *arg1, BattleCameraController *arg2, s16 arg3); // PORT: as defined in src/fragments/battle_engine/fragment79_37A6E0.c
void func_8410B8FC(f32 *arg0, f32 *arg1, s16 arg2);
// PORT: func_8410B974 is declared by the port (merge)
// PORT: func_8410BDA0 is declared by the port (merge)
// PORT: func_8410C720 is declared by the port (merge)
void func_8410C934(S1_unk_D_86002F34_00C *arg0, ActivePokemon *arg1, s16 arg2); // PORT: as defined in src/fragments/battle_engine/fragment79_37A6E0.c
extern void func_8410CAE4(S1_unk_D_86002F34_00C *arg0, ActivePokemon *arg1, s16 arg2); // PORT: as defined in src/fragments/battle_engine/fragment79_37A6E0.c
extern void func_8410CC90(S1_unk_D_86002F34_00C *arg0, ActivePokemon *arg1, s16 arg2); // PORT: as defined in src/fragments/battle_engine/fragment79_37A6E0.c
extern void func_8410DFC4(S1_unk_D_86002F34_00C *arg0, void *arg1); // PORT: as defined in src/fragments/battle_engine/fragment79_37A6E0.c
void func_8410E73C(u8 *arg0, ActivePokemon *arg1); // PORT: as defined in src/fragments/battle_engine/fragment79_37A6E0.c
extern void func_8410E878(u8 *arg0, ActivePokemon *arg1); // PORT: as defined in src/fragments/battle_engine/fragment79_37A6E0.c
extern void func_8410EA58(S1_unk_D_86002F34_00C *arg0, void *arg1, s16 arg2); // PORT: as defined in src/fragments/battle_engine/fragment79_37A6E0.c
extern void func_8410ED98(S1_unk_D_86002F34_00C *arg0, ActivePokemon *arg1, s32 arg2); // PORT: as defined in src/fragments/battle_engine/fragment79_37A6E0.c
extern void BattleAnim_UpdateCameraWave(u8 *arg0, ActivePokemon *arg1); // PORT: as defined in src/fragments/battle_engine/fragment79_380210.c
void func_84111248(void);
void func_841112C8(void);
extern void func_84111348(ActivePokemon *arg0, s32 arg1); // PORT: as defined in src/fragments/battle_engine/fragment79_380A00.c
// PORT: BattleAnim_SelectCameraPreset is declared by the port (merge)
extern s32 func_84111C8C(ActivePokemon *arg0); // PORT: as defined in src/fragments/battle_engine/fragment79_380A00.c
// PORT: func_84111CF8 is declared by the port (merge)
extern void func_84111D64(ActivePokemon *arg0, s32 arg1); // PORT: as defined in src/fragments/battle_engine/fragment79_380A00.c
void func_84111FEC(void);
// PORT: func_84112158 is declared by the port (merge)
// PORT: BattleAnim_SetAnimationAndFrame is declared by the port (merge)
extern void func_84112218(ActivePokemon *arg0, s32 arg1, s32 arg2); // PORT: as defined in src/fragments/battle_engine/fragment79_380A00.c
extern void func_84112564(ActivePokemon *arg0); // PORT: as defined in src/fragments/battle_engine/fragment79_380A00.c
// PORT: func_84112580 is declared by the port (merge)
extern void func_841125A4(ActivePokemon *arg0); // PORT: as defined in src/fragments/battle_engine/fragment79_380A00.c
// PORT: BattleAnim_RefreshSpeciesModel is declared by the port (merge)
// PORT: func_84112E40 is declared by the port (merge)
extern void func_84112FFC(ActivePokemon *arg0, u8 *arg1); // PORT: as defined in src/fragments/battle_engine/fragment79_380A00.c
extern void func_84113004(ActivePokemon *arg0, u8 *arg1); // PORT: as defined in src/fragments/battle_engine/fragment79_380A00.c
extern void func_8411300C(ActivePokemon *arg0, u8 *arg1); // PORT: as defined in src/fragments/battle_engine/fragment79_380A00.c
// PORT: func_841133EC is declared by the port (merge)
void func_84113560(s32 arg0);
extern void BattleAnim_ApplyAnimationRecord(ActivePokemon *arg0, s32 index); // PORT: as defined in src/fragments/battle_engine/fragment79_380A00.c
extern void BattleAnim_UpdateTimedFinishPhase(ActivePokemon *object); // PORT: as defined in src/fragments/battle_engine/fragment79_380A00.c
extern void BattleAnim_UpdateAscentPhase(ActivePokemon *arg0); // PORT: as defined in src/fragments/battle_engine/fragment79_380A00.c
extern void func_841157D8(ActivePokemon *arg0); // PORT: as defined in src/fragments/battle_engine/fragment79_380A00.c
void func_84115A24(ActivePokemon *arg0); // PORT: as defined in src/fragments/battle_engine/fragment79_380A00.c
// PORT: func_84116248 is declared by the port (merge)
extern void func_84116B40(ActivePokemon *arg0, s16 arg1); // PORT: as defined in src/fragments/battle_engine/fragment79_380A00.c
void func_84117C18(ActivePokemon *arg0); // PORT: as defined in src/fragments/battle_engine/fragment79_380A00.c
extern void func_8411C1D4(ActivePokemon *arg0, BattleCameraController *arg1, s32 arg2); // PORT: as defined in src/fragments/battle_engine/fragment79_380A00.c
void func_8411C7B8(ActivePokemon *arg0, void *arg1, s32 arg2); // PORT: as defined in src/fragments/battle_engine/fragment79_380A00.c
// PORT: func_8411DA2C is declared by the port (merge)
s32 func_8411DC80(u16 arg0, s32 *arg1, s32 arg2);
// PORT: func_8411E0A4 is declared by the port (merge)
// PORT: func_8411E140 is declared by the port (merge)
// PORT: func_8411E188 is declared by the port (merge)
// PORT: func_8411E1B4 is declared by the port (merge)
// PORT: func_8411E1BC is declared by the port (merge)
f32 func_8411E1CC(ActivePokemon *arg0); // PORT: as defined in src/fragments/battle_engine/fragment79_38D510.c
// PORT: func_8411E21C is declared by the port (merge)
// PORT: func_8411E224 is declared by the port (merge)
// PORT: func_8411E22C is declared by the port (merge)
// PORT: func_8411EE5C is declared by the port (merge)
// PORT: func_8411EE64 is declared by the port (merge)
// PORT: func_8411EE6C is declared by the port (merge)
extern void func_8411EE74(ActivePokemon *arg0); // PORT: as defined in src/fragments/battle_engine/fragment79_38D510.c
void func_8411EF08(ActivePokemon *arg0); // PORT: as defined in src/fragments/battle_engine/fragment79_38D510.c
// PORT: func_8411EF18 is declared by the port (merge)
// PORT: func_8411EF20 is declared by the port (merge)
extern void func_8411EF2C(ActivePokemon *arg0); // PORT: as defined in src/fragments/battle_engine/fragment79_38D510.c
// PORT: func_8411EF5C is declared by the port (merge)
extern GfxImage *func_8411EF64(ActivePokemon *arg0); // PORT: as defined in src/fragments/battle_engine/fragment79_38D510.c
f32 func_8411EF90(u8 *arg0);
// PORT: func_8411F1AC is declared by the port (merge)
extern void func_8411F400(S1_unk_D_86002F34_00C *arg0, ActivePokemon *arg1); // PORT: as defined in src/fragments/battle_engine/fragment79_38EBD0.c
extern void func_8411F4F4(S1_unk_D_86002F34_00C *arg0, ActivePokemon *arg1); // PORT: as defined in src/fragments/battle_engine/fragment79_38EBD0.c
// PORT: func_8411F558 is declared by the port (merge)
extern void func_8411F5F4(S1_unk_D_86002F34_00C *arg0, S1_unk_D_86002F34_00C *arg1); // PORT: as defined in src/fragments/battle_engine/fragment79_38EBD0.c
ActivePokemon *func_8411F750(s32 arg0); // PORT: as defined in src/fragments/battle_engine/fragment79_38EFE0.c
s32 BattleAnim_StepToS16(s16* arg0, s16 arg1, s16 arg2);
void BattleAnim_Vec3fSetPolarXZ(void *arg0, f32 arg1, s16 arg2);
// PORT: BattleAnim_InitSwayOffset is declared by the port (merge)
// PORT: func_841204BC is declared by the port (merge)
extern void func_84120BB4(S1_unk_D_86002F34_00C *arg0, ActivePokemon *arg1); // PORT: as defined in src/fragments/battle_engine/fragment79_38FB60.c
// PORT: func_84120E14 is declared by the port (merge)
extern void func_84120F5C(ActivePokemon *arg0, s16 step); // PORT: as defined in src/fragments/battle_engine/fragment79_38FB60.c
extern s32 func_841211CC(ActivePokemon *arg0, s16 arg1, s16 arg2); // PORT: as defined in src/fragments/battle_engine/fragment79_38FB60.c
void func_84124360(s32 *arg0, u8 arg1, u8 arg2);
void func_84124604(u8 arg0, u8 arg1);
void func_841246AC(u8 arg0, u8 arg1);
void func_84124798(u8 arg0);
void func_84124DEC(u8 arg0);
void func_84124E44(u8 arg0);
s32 func_84124EFC(u8 arg0, u8 *arg1);
s32 func_841251CC(u8 arg0);
void Battle_LoadMoveCommandStream(u8 move_id);
void func_84125424(u8 arg0);
void func_84125508(u8 *arg0, u16 arg1, u8 arg2);
void func_84125650(u8 *arg0, u8 arg1);
void func_84125734(u8 arg0);
s32 func_84125778(u8 arg0);
s32 func_84125B88(u8 arg0, u8 arg1, u8 arg2);
s32 func_84126064(u8 arg0);
s32 func_84126260(u8 arg0);
s32 func_841262C4(u8 arg0);
s32 func_84126320(u8 arg0);
s32 func_84126390(u8 arg0, u8 arg1);
s32 func_84126440(u8 arg0);
s32 func_8412676C(u8 arg0, u8 arg1);
s32 func_841267B4(u8 arg0, u8 arg1);
u16 func_84126804(u8 arg0, u16 arg1);
u16 func_84126850(u8 arg0, u16 arg1);
void func_8412693C(u8 arg0);
void func_84126994(u8 arg0);
void func_84126BA8(u8 arg0);
void func_84126BFC(u8 arg0);
void func_84126C3C(u8 arg0);
void func_84126FA0(u8 arg0);
s32 func_841270D8(u8 arg0, u8 arg1);
void func_84128B30(void);
s32 func_84129C8C(u8 arg0);
s32 func_8412A23C(u8 arg0,u8 arg1);
void func_84130EA8(void);
void Battle_RunSideCommandSequence(u8 arg0);
void Battle_InitializeActivePokemon(u8 arg0, u8 arg1);
void func_84131AB8(u8 arg0);
void func_84131EAC(u8 arg0);
u8 BattleMove_GetCurrentPriority(u8 side);
void Battle_QueueHpLossFeedback(u8 side);
void Battle_QueueSwitchInHpMessage(u8 arg0, s32 arg1, s32 arg2);
void func_84133924(u8 arg0);
void Battle_RefreshSideAfterSwitch(u8 side);
void Battle_ApplySwitchInState(u8 arg0);
void Battle_ResolveOpponentFaint(u8 side);
s32 Battle_ResolveSideAfterCommands(u8 side);
void BattleSnapshot_InitializeHeader(u8 *data, u8 arg1, u8 command);
void func_84134CBC(u8 arg0, u8 arg1);
void func_84134D80(u8 arg0, u8 arg1, u8 arg2);
void func_84134DD8(u8 arg0);
void func_84134E00(u8 arg0);
void func_84134E30(s32 arg0);
void func_84134F78(u8 arg0, u8 arg1);
void func_84134FEC(u8 arg0, u8 arg1);
void BattleSnapshot_SetPartyMember(u8 *snapshot, u8 side, u8 index);
void func_841351EC(void *arg0, u8 arg1);
void func_8413523C(u8 arg0, u8 arg1);
void func_8413543C(void);
void func_841358B0(void);
void BattleSnapshot_AppendText(u8 *snapshot, u16 text_id);
void func_84135B00(u16 arg0);
void func_84135B40(u16 arg0);
void func_84135BDC(void *arg0, u8 arg1, s16 arg2, u16 arg3, u16 arg4);
s32 func_84136014(void *arg0, u8 arg1, s16 arg2, u16 arg3, s32 arg4, s32 arg5);
s32 func_841360C0(u8 arg0, s16 arg1, u16 arg2, u8 arg3, u8 arg4);
s32 func_84136124(u8 arg0, s16 arg1, u16 arg2, u8 arg3, u8 arg4);
void func_84136218(u8 arg0, u8 arg1);
void func_841362E4(u8 arg0, u8 arg1, u8 arg2, u8 arg3, s32 arg4);
void BattleText_CollectEntriesForSide(u8 side);
void func_841365F4(u8 *arg0, u8 arg1, s16 arg2);
void func_84136678(u8 arg0, s16 arg1);
void func_841366C4(u8 arg0, s16 arg1);
void BattleSnapshot_SetSideChange(void *arg0, u8 arg1, s16 arg2, s16 arg3, u8 arg4);
void func_84136A9C(u8 arg0, s16 arg1, s16 arg2, u8 arg3);
void func_84136AF8(u8 arg0, s16 arg1, s16 arg2, u8 arg3);
void func_84136B60(void *arg0, u8 arg1, s16 arg2, u16 arg3);
void func_84136B9C(u8 arg0, s16 arg1, u16 arg2);
void func_84136BEC(u8 arg0, u16 arg1, u16 arg2);
void func_84136D40(u8 arg0);
void func_841383B4(u8 arg0, u8 arg1, u8 arg2);
void func_84138530(u8 arg0, u8 *arg1);
s32 func_8413860C(u8 arg0);
s32 func_8413888C(u8 arg0);
s32 func_84138960(u8 arg0);
void BattleSelection_ShowChoiceError(u8 arg0, u8 arg1);
void func_84138D74(u8 arg0);
void BattleSelection_ConfirmChoice(u8 side, u8 selection);
void func_84139244(u8 arg0);
void func_841392E0(u8 arg0);
void func_84139364(u8 arg0);
void func_84139528(u8 arg0, u8 arg1);
void BattleSelection_HandlePartyChoice(u8 arg0, u8 arg1);
void func_84139770(u8 arg0);
void func_841397FC(u8 arg0, u8 arg1);
void func_84139958(u8 arg0, u8 arg1);
void func_84139C54(u8 arg0);
void func_84139D94(u8 arg0);
void func_84139EB0(s32 arg0);
void func_84139F44(u8 arg0);
void func_8413A12C(u8 arg0, u8 arg1);
void func_8413A53C(u8 arg0);
void BattleSelection_EnterRosterSelection(u8 side, u8 partition, u8 element);
void BattleSelection_HandleSmallRosterInput(u8 side);
void BattleSelection_HandleLargeRosterInput(u8 side);
void BattleSelection_ProcessControllerPartitions(u8 arg0);
void Battle_HandleConfirmChoiceInput(u8 arg0);
void func_8413BE1C(u8 arg0);
void func_8413C2C0(u8 arg0);
void func_8413C6AC(u8 arg0, u16 arg1);
u8 func_8413D26C(u8 arg0, u8 arg1);
u8 * func_8413D29C(u8 arg0);
void func_8413D2C0(u8 arg0, s32 arg1);
void func_8413D2E4(u8 arg0);
void BattleParty_InitializeFallbackTeam(u8 arg0);
void Battle_LoadPlayerDeck(u8 arg0);
void func_8413E410(u8 arg0);
s32 func_8413E490(u8 arg0);
void func_8413E514(void);
void ParticleGfx_SetPrimColor_fragment79(u8 r, u8 g, u8 b, u8 a);
s32 func_8413E840(f32 arg0);
s32 func_8413E890(f32 arg0);
void func_8413EC88(s16 arg0, s16 arg1, u16 arg2, u16 arg3, void *arg4);
void func_8413ED28(s16 arg0, s16 arg1, u16 arg2, u16 arg3);
void func_8413F12C(s16 arg0, s16 arg1, u16 arg2, u16 arg3);
void func_8413F32C(s16 arg0, s16 arg1, u8 arg2);
void func_8413F390(s16 arg0, s16 arg1, s16 arg2, u16 arg3);
void func_8413F498(s16 arg0, s16 arg1, s16 arg2, u16 arg3);
void func_8413F5A8(s16 arg0, s16 arg1, u16 arg2, u16 arg3);
void func_8413F5F4(s16 arg0, s16 arg1, s32 arg2);
void func_8413F640(s16 arg0, s16 arg1, s32 arg2);
void func_8413F858(s16 arg0, s16 arg1, u16 arg2, u16 arg3);
void func_8413FBC4(s16 arg0, s16 arg1, u8 arg2);
u8 func_8413FD04(u8 arg0, u8 arg1, u8 arg2);
void func_84140718(void *arg0);
void func_84141D1C(u8 *state);
void func_84141F20(u8 *arg0);
void func_84142B78(void *arg0);
void BattlePanel_DrawPartyLevelHpGrid(u8 *state);
void func_84143E64(u16 arg0, u16 arg1, s32 arg2, u16 arg3, s32 arg4);
void func_84144118(u8 *arg0);
void func_84144514(void *arg0);
void func_84144634(u8 *state);
u8 * func_841460C0(u8 arg0, u8 arg1, u8 arg2);
void func_84146B0C(u8 *arg0, s32 arg1);
void BattleUi_UpdateElementColor(u8 *element, s32 palette_index);
void func_84146F24(u8 *arg0, s32 arg1, u8 arg2);
void func_84147008(u8 *arg0, u8 arg1);
void func_841470C4(u8 * arg0, u8 arg1, u32 arg2);
void func_84147228(u8 arg0, u8 arg1, u8 arg2, u8 arg3, s32 arg4);
void func_84147270(u8 *arg0, u8 arg1, s16 arg2);
void func_841474B4(u8 *arg0, s16 arg1, s16 arg2, u8 arg3, s16 arg4);
void func_841476E0(u8 *arg0, s16 arg1, u8 arg2, u8 arg3, s32 arg4);
void func_8414782C(void *arg0, s16 arg1, f32 arg2);
void func_84147968(void *arg0, s16 arg1);
void func_84147A04(void *arg0, s16 arg1);
u8 func_84148470(u8 arg0);
s32 func_84148494(u8 arg0, u8 arg1, u8 arg2);
s32 func_841484CC(u8 arg0, u8 arg1, u8 arg2, u8 arg3);
u16 func_84148520(u16 arg0, u16 arg1, u8 arg2);
u16 func_84148560(u16 arg0, u16 arg1, u8 arg2);
void func_841485A4(u8 *arg0, u16 arg1, u16 arg2);
void func_84148650(u8 arg0);
void func_84148D54(u8 arg0);
void func_84149294(u8 arg0);
void func_84149D54(void *arg0, u8 arg1, u8 arg2);
u8 func_8414A270(u8 arg0);
void func_8414A440(u8 *arg0, u8 arg1, u8 arg2);
void func_8414A4E4(u8 *arg0, u8 arg1, u8 arg2, u8 arg3);
void func_8414A59C(u8 *recp, u8 side);
void func_8414B574(void);
s32 func_8414BF10(u8 arg0, u8 arg1);
s32 func_8414BF94(u8 side, u8 slot);
s32 func_8414C048(u8 arg0, u8 arg1, u8 arg2);
void func_8414C18C(void);
s32 func_8414C924(u8 arg0, u8 arg1);
u8 * func_8414C960(u8 arg0);
void func_8414C9AC(u8 *arg0, u8 arg1);
void func_8414D720(Frag79Entry *arg0, u8 arg1);
void BattleEffects_AddMoveTypeResponse(Fragment79EffectView *view, u8 side);
void func_8414DC58(s32 arg0, u8 arg1);
void func_8414E880(s32 arg0);
void func_8414EA4C(s32 arg0);
void BattleEffects_ApplyOpposingByteWeight(s32 state);
void func_8414EC18(s32 arg0);
void func_8414F444(u8 *arg0, u8 arg1);
void func_8414F4A0(s32 arg0, s32 arg1);
void BattlePlan_ApplyPursuitMultiplier(u8 *state, u8 side);
void BattlePlan_ScoreStatIncrease(u8 *plan, u8 side, u8 move, u8 chance, u8 stage, u8 gain);
void BattlePlan_ScoreStatReduction(u8 *plan, u8 side, u8 move, u8 chance, u8 stage, u8 drop);
s32 func_84151420(u8 *arg0, u8 arg1);
void func_84151B8C(s32 arg0, u8 arg1, u8 arg2);
void func_84152AC0(void *arg0, u8 arg1);
void func_84154820(u8 arg0, u8 arg1);
void func_84154948(u8 arg0);
u8 func_84154B24(void);
u8 * func_84154B30(u8 arg0);
u8 * func_84154B64(u8 arg0);
s32 func_84154B9C(u8 arg0, u16 arg1);
void func_84154C10(u8 *arg0, u8 arg1);
void func_841551D4(u8 *arg0, u8 arg1, u8 arg2);
void func_8415541C(u8 *arg0, u8 arg1, u8 arg2);
void func_841554B4(u8 *arg0, u8 arg1, u8 arg2);
s32 func_84155544(u8 *arg0, u8 arg1);
s32 BattleRecord_HasPoweredMoveOfType(u8 *record, u8 type);
s32 BattleRecord_HasMove(u8 *record, u8 move);
s32 func_841556C4(u8 *arg0, u8 arg1);
void func_841557B0(void);
void BattleMoveState_RefreshSelectedStats(u8 side);
void BattleMoveState_CopySelectedMoves(u8 side);
void BattleMoveState_UpdateMoveSlot(u8 side, u8 slot);
u8 BattleMoveState_FindStrongestMove(u8 side, u8 category);
void func_84155F28(u8 arg0, u8 arg1);
void func_84156464(u8 arg0);
void func_841566D0(u8 arg0, u8 arg1, u8 arg2);
void func_84156730(u8 arg0, u8 arg1);
s32 func_84156774(u8 arg0, u8 arg1);
void func_841567B8(u8 arg0, u8 arg1);
void BattleAnim_EffectSecondaryOwnerAnchorPosition(f32 *position);
f32 BattleAnim_SampleTerrainHeightAndSlope(f32 x, f32 z, f32 *slope);
void BattleAnim_InitializeTerrainGrid(s32 orientation, s16 warmup, s32 duration);
void PhaseGrid16_AddRipple(s16 origin_column, s16 origin_row);
void PhaseGrid16_RecomputeNormal(s32 row, s32 column);
void FlatGrid16_RecomputeNormal(s32 row, s32 column);
Gfx* func_84163380(Gfx* arg0, Vec3f* arg1, Vec3f* arg2, Vec3f* arg3, f32 arg4, u8 arg5, u8 arg6, u8 arg7, u8 arg8);
void FourStreamTrail_Start(f32 arg0, f32 arg1, f32 arg2, f32 arg3, f32 arg4, f32 arg5, u8 arg6, u8 arg7, u8 arg8, u8 arg9, f32 argA, f32 argB, f32 argC, s16 argD);
void OwnerLinkedFourStream_Start(f32 arg0, f32 arg1, f32 arg2, f32 arg3, f32 arg4, f32 arg5, u8 arg6, u8 arg7, u8 arg8, u8 arg9, f32 arg10, f32 arg11, f32 arg12, s16 arg13);
void OwnerAnchoredFourStream_Start(f32 arg0, f32 arg1, f32 arg2, f32 arg3, f32 arg4, f32 arg5, u8 arg6, u8 arg7, u8 arg8, u8 arg9, f32 argA, f32 argB, f32 argC, s16 argD);
void TrailEffectPool_Start(f32 arg0, f32 arg1, f32 arg2, f32 arg3, f32 arg4, f32 arg5, u8 arg6, u8 arg7, u8 arg8, u8 arg9, f32 argA, f32 argB, f32 argC, s16 argD);
void AuxiliaryEffect_Spawn(s16 arg0, f32 arg1, f32 arg2, f32 arg3, s16 arg4, f32 arg5);
Gfx* AuxiliaryEffect_Draw(s16 slot, Gfx* gfx);


extern s32 D_8416A210;
extern ScriptCommand D_8416A218[];
extern u8 D_8418393C;
extern u16 D_84183BDC[6];
extern BattleCameraStep D_84184148; // PORT: the port's declaration (merge)
extern u8 *D_84187530;
extern u8 D_84190410;
extern u8 D_84190411;
extern S1_unk_D_86002F34_00C D_84190428, D_841910E0, D_84190230, D_84190320; // PORT: the port's declaration (merge)
extern struct SceneLoadContext *D_84190518; // PORT: the port's declaration (merge)
extern S1_unk_D_86002F34_00C D_84190428, D_841910E0, D_84190230, D_84190320; // PORT: the port's declaration (merge)
extern BattleCameraController *D_841911E0; // PORT: the port's declaration (merge)
extern BattleCameraController *D_841911E8; // PORT: the port's declaration (merge)
extern s32 D_841911EC;
extern u8 D_841911F8;
extern u8 D_841911FA;
extern u8 D_84193DDC;
extern u8 D_841951BC;
extern u8 D_841951BD;
extern s8 D_841951C1;
extern s8 D_841951C2;
extern u8 D_841951C3;
extern u8 D_841951D2;
extern u8 D_841951E4;
extern u8 D_841951E5;
extern u8 D_84195218[];
extern u8 D_84195280[];
extern u8 D_84199D81;
extern u8 D_8419A006;
extern struct unk_D_8419A008 D_8419A008[];

/* Accessed through D_84190194 in fragment battle_engine; fields are the offsets those accesses use. */
typedef struct unk_D_84190194 {
    /* 0x00 */ char unk_00[0x1E];
    /* 0x1E */ s16 unk_1E;
    /* 0x20 */ s16 unk_20;
    /* 0x22 */ s16 unk_22;
    /* 0x24 */ char unk_24[0x83];
    /* 0xA7 */ u8 unk_A7;
} unk_D_84190194;
extern ActivePokemon *D_84190194; // PORT: the port's declaration (merge)

/* Accessed through D_84187330 in fragment battle_engine; fields are the offsets those accesses use. */
typedef struct unk_D_84187330 {
    /* 0x00 */ char unk_00[0x4];
    /* 0x04 */ s16 unk_04;
    /* 0x06 */ s16 unk_06;
    /* 0x08 */ s16 unk_08;
    /* 0x0A */ char unk_0A[0x2];
    /* 0x0C */ void *unk_0C;
} unk_D_84187330;
extern u8 *D_84187330; // PORT: untyped (was unk_D_84187330 *): the block is allocated and read at N64 offsets

extern u8 *D_84193DD0;
extern u8 *D_84195208[];
extern u8 *D_84195200[];
extern u8 *D_8418CA20[256]; // PORT: sized: indexed by a u8 id (BattleAnim_RegisterAssetTable stores up to [255]); unsized, the lift clips it at D_8418CAB0
extern BattleCameraController *D_841911E4; // PORT: the port's declaration (merge)
/* Trail pool zeroed with 0x5C90 bytes in fragment79_3C60B0.c. */
extern TrailPoolRecord D_8419F070[];
/* Pointer table indexed as words in fragment79_3BFC40.c/393CA0.c. */
// PORT: D_841951FC is a macro in the port headers
/* 32x32 GfxImage handles from func_800071A4 (depth buffers attached in
   fragment79_379E90.c). */
extern GfxImage *D_84190414, *D_84190418; // PORT: the port's declaration (merge)
extern GfxImage *D_84190414, *D_84190418; // PORT: the port's declaration (merge)
extern unk_D_84190218 D_84190218;
/* Anchor-position table with 0xC-byte entries (three f32 offsets), read as
   ((f32 (*)[3])D_8418C958)[idx] in fragment79_373F70.c. */
extern u8 D_8418C958[];
/* Accessed through D_841951F0 in fragment battle_engine; fields are the offsets those accesses use. */
typedef struct unk_D_841951F0 {
    /* 0x00 */ char unk_00[0x2];
    /* 0x02 */ u8 unk_02;
    /* 0x03 */ char unk_03[0x9BD];
    /* 0x9C0 */ u8 unk_9C0;
    /* 0x9C1 */ u8 unk_9C1;
    /* 0x9C2 */ u8 unk_9C2;
    /* 0x9C3 */ u8 unk_9C3;
    /* 0x9C4 */ u8 unk_9C4;
    /* 0x9C5 */ u8 unk_9C5;
    /* 0x9C6 */ u8 unk_9C6;
    /* 0x9C7 */ u8 unk_9C7;
    /* 0x9C8 */ u8 unk_9C8;
    /* 0x9C9 */ char unk_9C9[0xB];
    /* 0x9D4 */ void *unk_9D4;
    /* 0x9D8 */ void *unk_9D8;
} unk_D_841951F0;
extern u8 *D_841951F0; // PORT: untyped (was unk_D_841951F0 *): the block is allocated and read at N64 offsets

/* Accessed through D_84191208 in fragment battle_engine; fields are the offsets those accesses use. */
typedef struct unk_D_84191208 {
    /* 0x00 */ char unk_00[0x5BC];
    /* 0x5BC */ s32 unk_5BC;
    /* 0x5C0 */ s32 unk_5C0;
    /* 0x5C4 */ char unk_5C4[0xA8];
    /* 0x66C */ s32 unk_66C;
    /* 0x670 */ s32 unk_670;
    /* 0x674 */ s32 unk_674;
    /* 0x678 */ char unk_678[0x170];
    /* 0x7E8 */ s16 unk_7E8;
    /* 0x7EA */ char unk_7EA[0x2];
    /* 0x7EC */ u16 unk_7EC;
} unk_D_84191208;
extern ActivePokemon *D_84191208; // PORT: the port's declaration (merge)

/* Accessed through D_8419120C in fragment battle_engine; fields are the offsets those accesses use. */
typedef struct unk_D_8419120C {
    /* 0x00 */ char unk_00[0x1];
    /* 0x01 */ u8 unk_01;
    /* 0x02 */ char unk_02[0x1B];
    /* 0x1D */ u8 unk_1D;
    /* 0x1E */ char unk_1E[0x5A2];
    /* 0x5C0 */ s32 unk_5C0;
    /* 0x5C4 */ char unk_5C4[0x94];
    /* 0x658 */ s16 unk_658;
    /* 0x65A */ char unk_65A[0x12];
    /* 0x66C */ s32 unk_66C;
    /* 0x670 */ s32 unk_670;
    /* 0x674 */ s32 unk_674;
    /* 0x678 */ char unk_678[0x174];
    /* 0x7EC */ u16 unk_7EC;
} unk_D_8419120C;
extern ActivePokemon *D_8419120C; // PORT: the port's declaration (merge)

#endif // _FRAGMENT79_H_
