#ifndef _71E10_H_
#define _71E10_H_

#include "global.h"


typedef struct {u8 pad[0x1D];u8 value;u8 rest[0x3A];} R;

// PORT: a battle's rules (0x44 bytes, no pointers). The 14 built-in sets are D_8009F470..D_8009F7E4, reached through
// the pointer table D_8009F828 (func_800718B8); a custom set is copied into the battle-setup context
// (unk_D_8009DF70.unk_3C). Field roles come from the readers in this file, fragment14 and fragment79.
typedef struct BattleRules {
    /* 0x00 */ char name[0x14];  // shown when unk_3E < 0 (custom rules)
    /* 0x14 */ u8 allowed[0x20]; // one bit per species, MSB first (func_80071CD0)
    /* 0x34 */ s16 unk_34;       // the set's index; func_80071250 tests 1..4
    /* 0x36 */ u8 minLevel;
    /* 0x37 */ u8 maxLevel;
    /* 0x38 */ u16 levelSumLimit; // 600, or 155 for the Poke Cup sets
    /* 0x3A */ u16 unk_3A;        // func_800718E4
    /* 0x3C */ s16 unk_3C;        // func_80071914
    /* 0x3E */ s16 unk_3E;        // >= 0: the name is text 0xF entry unk_3E
    /* 0x40 */ u32 unk_40;        // flags, read MSB first: bit 31 six Pokemon and the sum of all levels, bit 30
                                  // duplicate species allowed, bit 29 duplicate items allowed, bit 27 (fragment79),
                                  // bit 26 held items allowed (fragment14 func_8130785C clears them otherwise)
} BattleRules;


/* Function prototypes */
s32 func_80071210(BattleRules *arg0);
s32 func_80071230(BattleRules *arg0);
s32 func_80071250(BattleRules *arg0);
s32 func_8007126C(BattleRules *arg0, s32 arg1, s32 arg2);
s32 func_800712DC(BattleRules *arg0, void *arg1);
s32 func_8007131C(R *arg0);
s32 func_800714E8(BattleRules *rules, R *roster);
s32 func_80071890(BattleRules *arg0, s32 arg1);
/* PORT: func_800718B8 is declared in port_types.h */ // PORT: returns the record (was s32)
void *func_800718E4(BattleRules *arg0); // PORT: returns func_8004D690's pointer
s16 func_80071914(BattleRules *arg0);

#endif // _71E10_H_
