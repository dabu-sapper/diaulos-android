// The trainer memory screen (hippodrome-utils docs/specs/TRAINER_MEMORY.md), Stadion's memory_screen.c for Stadium 2:
// on the "Choose from which entry?" dialog (Registered POKéMON / Register POKéMON / Rental Only, fragment14's
// func_8131058C) of a cup or a Gym Leader Castle room, a C button opens a list of its trainers with what the player has
// learned about each: its name once reached, its team, the moves seen and the speed estimates. D-pad or C-Up / C-Down
// moves through the list; B, C-Left or C-Right closes it. The dialog keeps running under it, but sees no buttons while
// it is open.
//
// This file keeps the screen's state on the game thread and publishes what it shows each frame; memory_screen.cpp
// draws it with ImGui over the game's picture, so nothing of it is left in the game's frame buffer when it closes.
#include <stdio.h>
#include <string.h>

#include "global.h"
#include "controller.h"
#include "main_pool.h"
#include "4420.h"
#include "6AA80.h"
#include "641E0.h"
#include "638E0.h"
#include "36220.h"
#include "audio_cue_dispatch.h"

#include "enhancements/enhancements.h"
#include "enhancements/battle_cards.h"

#include <hippodrome/speed_estimate.h>
#include <hippodrome/trainer_memory.h>
#include <hippodrome/window_anim.h>

#define MS_BTN_A 0x8000
#define MS_BTN_B 0x4000
#define MS_BTN_DUP 0x0800
#define MS_BTN_DDOWN 0x0400
#define MS_BTN_CUP 0x0008
#define MS_BTN_CDOWN 0x0004
#define MS_BTN_CANY 0x000F

// func_800226C0's sounds as the dialog plays them (func_8131058C): 1 the cursor moving, 3 backing out, 5 a window
// coming up
#define SFX_SCROLL 1
#define SFX_BACK 3
#define SFX_OPEN 5

#define TEXT_SPECIES_NAMES 0 // func_8004C874 table: entry species - 1
#define TEXT_MOVE_NAMES 6    // entry move - 1
#define SPECIES_MAX 251
#define MOVE_MAX 251

// The trainer sets (func_8006A73C's numbers) are files of ROM archive 0xB: a count byte, then the trainers' 0x98-byte
// records from +4, in the order they are met (D_8009DF70 unk_12). The counts are read once per set.
#define TRAINER_SETS 72
static s16 sSetCount[TRAINER_SETS]; // 0 = not read yet, -1 none

static s32 TrainerCount(s32 set) {
    void* archive;
    u8* table;
    if (set < 0 || set >= TRAINER_SETS) return 0;
    if (sSetCount[set] == 0) {
        sSetCount[set] = -1;
        archive = BinArchive_Open((void*)(uintptr_t)func_800356CC(0xB), 0, 1, 0);
        if (archive != NULL) {
            table = func_80004B4C(archive, set);
            if (table != NULL) {
                sSetCount[set] = (table[0] > 0 && table[0] <= PORT_MEM_ROWS) ? table[0] : -1;
                main_pool_try_free(table);
            }
            main_pool_try_free(archive);
        }
    }
    return sSetCount[set] > 0 ? sSetCount[set] : 0;
}

static s32 sEntered;
static OSTime sLastFrame;
static s32 sRows;
static hu_tm_key sKeys[PORT_MEM_ROWS];
static s32 sCursor;
static hu_window_anim sAnim;

// The dialog comes up: its trainers (the same keys the battles keep, PortEnh_TmKey), the memory file read now
// rather than on opening.
static void Enter(void) {
    hu_tm_key key;
    const unk_D_8009DF70* ctx = D_8009DF70;
    s32 n, i;
    (void)Port_Enh_Memory();
    sEntered = 1;
    sCursor = 0;
    sRows = 0;
    hu_window_anim_init(&sAnim, 8, 6);
    if (ctx != NULL && PortEnh_TmKey(&key, 0)) {
        n = TrainerCount(func_8006A73C(ctx->unk_00, ctx->unk_02, ctx->unk_04 & 1));
        for (i = 0; i < n && i < PORT_MEM_ROWS; i++) {
            sKeys[i] = key;
            sKeys[i].trainer = (u8)i;
        }
        sRows = i;
    }
    if (Port_Enh_Log()) {
        fprintf(stderr, "[enh] memory screen: mode 0x%x division %d round2 %d, %d trainers\n",
                ctx != NULL ? ctx->unk_00 : -1, ctx != NULL ? ctx->unk_02 : -1, ctx != NULL ? (ctx->unk_04 & 1) : -1,
                (int)sRows);
    }
}

static void Utf8(const void* game_text, char* out, s32 size) {
    Port_TextToUtf8((const char*)game_text, out, size);
}

static void Publish(void) {
    static PortEnhMemoryView v;
    const hu_tm* tm = Port_Enh_Memory();
    const hu_tm_trainer* t;
    s32 i, k;

    memset(&v, 0, sizeof v);
    v.open = hu_window_anim_visible(&sAnim);
    v.size = hu_window_anim_size(&sAnim);
    v.fill = hu_window_anim_fill(&sAnim);
    v.rows = sRows;
    v.cursor = sCursor;
    for (i = 0; i < sRows; i++) {
        char name[HU_TM_NAME_BYTES + 1];
        t = hu_tm_find(tm, sKeys[i]);
        v.reached[i] = (t != NULL && (t->flags & HU_TM_REACHED)) ? 1 : 0;
        if (v.reached[i]) {
            memcpy(name, t->name, HU_TM_NAME_BYTES);
            name[HU_TM_NAME_BYTES] = '\0';
            Utf8(name, v.rowNames[i], sizeof v.rowNames[i]);
        }
    }
    t = hu_tm_find(tm, sKeys[sCursor]);
    v.teamCount = (t != NULL && (t->flags & HU_TM_TEAM_KNOWN)) ? t->team_count : 0;
    for (i = 0; i < v.teamCount; i++) {
        const hu_tm_mon* m = &t->team[i];
        PortEnhMemoryMon* out = &v.team[i];
        const u8 sp = m->species;
        const u8 base = (sp >= 1 && sp <= SPECIES_MAX) ? Pokemon_GetBaseStat(sp, 3) : 0;
        out->species = sp;
        if (sp >= 1 && sp <= SPECIES_MAX) {
            Utf8(func_8004C874(TEXT_SPECIES_NAMES, sp - 1), out->name, sizeof out->name);
        }
        out->level = m->level;
        // (the opponents' stat experience is not known: the whole range)
        out->hasSpeed = hu_tm_mon_speed(m, base, 0, HU_STAT_EXP_MAX, &out->speed) ? 1 : 0;
        for (k = 0; k < HU_TM_MOVES; k++) {
            const u16 move = m->moves[k];
            out->moveTypes[k] = HU_TYPE_UNKNOWN;
            if (move >= 1 && move <= MOVE_MAX && (m->seen & (1 << k))) {
                Utf8(func_8004C874(TEXT_MOVE_NAMES, move - 1), out->moves[k], PORT_ENH_TEXT);
                out->moveTypes[k] = PortEnh_HuType(func_80062D98((u8)move));
            } else if (move != 0) {
                strcpy(out->moves[k], "-"); // not seen yet (an empty slot of the known moveset shows nothing)
            }
        }
    }
    Port_Enh_PublishMemory(&v);
}

// The screen under it sees no buttons (and no stick-as-D-pad) this frame. Only the edges are cleared: the held
// buttons stay, so the game's next poll doesn't see them pressed again.
static void TakeButtons(ControllerState* c) {
    c->buttonsPressed = 0;
    c->buttonsRepeat = 0;
    c->buttonsReleased = 0;
}

s32 Port_EnhEntryDialogFrame(s32 pad) {
    ControllerState* c = (pad >= 0 && pad < 4) ? &D_800CE060[pad] : NULL;
    const OSTime now = osGetTime();
    u16 pressed, repeat;
    s32 took = 0;

    // a gap of more than a few frames: the dialog has come up again
    if (sEntered && now - sLastFrame > OS_USEC_TO_CYCLES(200000)) {
        hu_window_anim_reset(&sAnim);
        sEntered = 0;
    }
    sLastFrame = now;
    if (!Port_Enh_TrainerMemoryEnabled() || c == NULL) {
        sEntered = 0;
        return 0;
    }
    if (!sEntered) Enter();
    if (sRows == 0) return 0; // Free Battle, the Challenge Cup and the other modes without fixed trainers
    pressed = c->buttonsPressed;
    repeat = c->buttonsRepeat;
    if (!hu_window_anim_visible(&sAnim)) {
        if (pressed & MS_BTN_CANY) {
            func_800226C0(SFX_OPEN);
            hu_window_anim_set(&sAnim, true);
            took = 1;
        }
    } else {
        if (hu_window_anim_is_open(&sAnim)) {
            if (pressed & (MS_BTN_B | (MS_BTN_CANY & ~(MS_BTN_CUP | MS_BTN_CDOWN)))) {
                func_800226C0(SFX_BACK);
                hu_window_anim_set(&sAnim, false);
            } else if (repeat & (MS_BTN_DUP | MS_BTN_CUP)) {
                func_800226C0(SFX_SCROLL);
                sCursor = (sCursor + sRows - 1) % sRows;
            } else if (repeat & (MS_BTN_DDOWN | MS_BTN_CDOWN)) {
                func_800226C0(SFX_SCROLL);
                sCursor = (sCursor + 1) % sRows;
            }
        }
        took = 1; // (also while it opens and closes)
    }
    if (took) TakeButtons(c);
    hu_window_anim_tick(&sAnim);
    Publish();
    return took;
}
