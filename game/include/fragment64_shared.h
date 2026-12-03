#ifndef FRAGMENT64_SHARED_H
#define FRAGMENT64_SHARED_H

#include "global.h"
#include "geo.h"

/*
 * Entry of the update list run by func_87F0277C (//@src/fragments/minigame_shared_library/fragment64_324FB0.c): for each
 * entry with bit 0 of unk_0C set it calls unk_08 and increments unk_1C. D_87F119DC is the entry being
 * updated; the update callbacks of fragments 49-64 read their entry through it. unk_20 points to
 * data owned by the entry's fragment. Layout from the accesses in those fragments; unlisted bytes
 * are not accessed through D_87F119DC.
 */
typedef struct unk_func_87F0277C {
    /* 0x00 */ struct unk_func_87F0277C *unk_00;
    /* 0x04 */ struct unk_func_87F0277C *unk_04;
    /* 0x08 */ void (*unk_08)(void);
    /* 0x0C */ s32 unk_0C;
    /* 0x10 */ S1_Vec3f unk_10;
    /* 0x1C */ s32 unk_1C;
    /* 0x20 */ void *unk_20;
    /* 0x24 */ u8 unk_24;
    /* 0x25 */ u8 unk_25;
    /* 0x26 */ char unk_26[0x12];
    /* 0x38 */ void *unk_38;
    /* 0x3C */ char unk_3C[0x4];
    /* 0x40 */ u8 unk_40;
    /* 0x41 */ u8 unk_41;
    /* 0x42 */ S1_Vec3s unk_42;
    /* 0x48 */ S1_Vec3f unk_48;
    /* 0x54 */ S1_Vec3f unk_54;
    /* 0x60 */ u8 unk_60;
    /* 0x61 */ u8 unk_61;
    /* 0x62 */ u8 unk_62;
    /* 0x63 */ u8 unk_63;
    /* 0x64 */ s16 unk_64;
    /* 0x66 */ char unk_66[0x2];
    /* 0x68 */ void *unk_68;
    /* 0x6C */ s32 unk_6C;
    /* 0x70 */ char unk_70[0xC];
    /* 0x7C */ s32 unk_7C;
    /* 0x80 */ char unk_80[0x44];
    /* 0xC4 */ s32 unk_C4;
} unk_func_87F0277C;

/* PORT: the pooled model object behind unk_func_87F0277C, as a host struct: the list links, the update callback and
 * its state (N64 0x00-0x23), then the model object (S1_unk_D_86002F58_004_000, N64 0x24-0x18B), whose fields
 * unk_func_87F0277C flattens (unk_24 = model.unk_000.unk_00, unk_38 = model.unk_000.unk_14, ...). 0x18C bytes on the
 * N64; the pools (F2684State) step by sizeof(MinigameModelSlot). */
typedef struct MinigameModelSlot {
    /* 0x00 */ struct MinigameModelSlot *prev;
    /* 0x04 */ struct MinigameModelSlot *next;
    /* 0x08 */ void (*update)(void); // func_87F0277C calls it with D_87F119DC = this slot
    /* 0x0C */ s32 flags;            // bit 0: in use
    /* 0x10 */ S1_Vec3f unk_10;
    /* 0x1C */ s32 frames;           // counted by func_87F0277C
    /* 0x20 */ union {
        void *data;    // owned by the slot's fragment
        s32 dataIndex; // or an index (a player, a table row), as some fragments keep there
    };
    /* 0x24 */ S1_unk_D_86002F58_004_000 model;
} MinigameModelSlot;

/* PORT: the pool of MinigameModelSlot (func_87F0252C): the slots array, and the in-use list in allocation order.
 * 0x14 bytes on the N64. */
typedef struct F2684State {
    /* 0x00 */ s32 count;
    /* 0x04 */ s32 used;
    /* 0x08 */ MinigameModelSlot *items;
    /* 0x0C */ MinigameModelSlot *head;
    /* 0x10 */ MinigameModelSlot *tail;
} F2684State;

// The pool API (func_87F0252C ...) is declared in port_types.h

extern void *D_87F119DC; // PORT: untyped (was unk_func_87F0277C *): the fragments read this object at N64 byte offsets, and unk_func_87F0277C has pointer fields

/* Queue state func_87F0277C (//@src/fragments/minigame_shared_library/fragment64_324FB0.c) stores in D_87F119D8;
 * its type is unknown. */
extern void *D_87F119D8;


/* Byte buffer in fragment 64's overlay that fragments 47-61 pass to func_8003F03C/func_87F0252C
 * (every use is address-only). */
extern S1_GraphNode D_87F15B70[1]; // PORT: a graph container node (GeoNode_CreateContainer), host-sized

/* Scene buffer passed as the output buffer to func_87F0D48C in fragments 49/59 (decayed);
 * fragment64 hands its address to GeoNode_CreateContainer/func_87F029EC. */
extern S1_GraphNode D_87F119C0[1]; // PORT: a graph container node (GeoNode_CreateContainer), host-sized

/* Accessed through D_87F11980 in fragment 64; fields are the offsets those accesses use. */
typedef struct unk_D_87F11980 {
    /* 0x00 */ char unk_00[0x4];
    /* 0x04 */ void *unk_04;
    /* 0x08 */ char unk_08[0x4];
    /* 0x0C */ s32 unk_0C;
    /* 0x10 */ u32 unk_10;
    /* 0x14 */ char unk_14[0x4];
    /* 0x18 */ void *unk_18;
    /* 0x1C */ char unk_1C[0xC];
    /* 0x28 */ u8 unk_28;
} unk_D_87F11980;
extern u8 *D_87F11980; // PORT: byte view; the block is read at N64 offsets (unk_D_87F11980 has pointer fields)

/* PORT: the mini-games' input reader (func_87F0E390 / func_87F0E524), as a host struct: 0xC bytes on the N64, whose
 * offsets are given. With no player on any port (session byte 0x2182), it counts frames and, past the caller's
 * limit, presses every button once (0xFFFF). */
typedef struct MinigameInput {
    /* 0x0 */ s32 idleFrames;
    /* 0x4 */ u8 *session;  // byte 0x2182: the ports players hold
    /* 0x8 */ s8 port;      // the port that pressed, -1 none (func_87F0E650)
} MinigameInput;
void func_87F0E390(MinigameInput *arg0, u8 *arg1);
u16 func_87F0E39C(MinigameInput *arg0, s32 arg1, s32 arg2);
s32 func_87F0E420(MinigameInput *arg0, s32 arg1, s32 arg2);
void func_87F0E504(MinigameInput *arg0, s32 arg1);
s32 func_87F0E524(MinigameInput *arg0, s32 arg1, s32 arg2);
s32 WidgetTree_RunMessagePanelSilent_fragment64(MinigameInput *arg0, s32 arg1);
s32 func_87F0E610(MinigameInput *arg0, s32 arg1);
s32 func_87F0E630(MinigameInput *arg0, s32 arg1);
s8 func_87F0E650(MinigameInput *arg0);
#endif // FRAGMENT64_SHARED_H
