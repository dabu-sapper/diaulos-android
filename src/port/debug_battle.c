// Battle Debug: a row the port adds to the debug menu (debug_menu_extras.c). It lists every Gym Leader Castle trainer
// (round 1 or 2) and the extra castle trainers (CAL, EARL; glc_extra_trainers.c), and plays a battle against the one
// picked with all of the trainer's own data: team, COM AI profile, lines and picture (the row's text group), stage and
// music. The player picks a team on the castle's team entry screen as usual (rentals, Game Pak, registered teams).
//
// The battle is a Gym Leader Castle battle (mode 0x300) set up the way the castle driver (func_80067B8C, 67F00.c) sets
// one up after its map: the gym's node gives the room, the battle-prep table (func_8006A73C) and the music
// (func_80067930); the row picks the trainer. It runs the castle driver's states 3-8 (team entry, battle prep,
// order select, battle, after the battle) and comes back here instead of to the map. While it runs
// (Port_BattleDebug_Active):
// - the castle's Cup format is off (Port_GlcCup_Active), so the trainer is the castle's own and not the cup's;
// - battle prep keeps the castle progress in the save as it is (fragment20_128B10.c skips func_826036DC);
// - an extra trainer's row is served as a one-row battle-prep table of its own (Port_BattleDebug_LoadTable), and the
//   battle uses the trainer's own stage and music, as in the Cup format. The room is the Elite Four's (the 5th cup's
//   entry, where the Cup format plays CAL and EARL).
// Continues in the Gym Leader Castle work as in the castle: with them on, Continue after a loss replays the battle.
//
// Controls: Up/Down pick (Left/Right a page), L or R the round, A battle, B back to the debug menu.
// Test route: PORT_BOOT_SCENE=debug:17 opens it (tools/screen_diff/routes/battle_debug_earl.route).
#include <stdio.h>
#include <string.h>

#include "global.h"
#include "main_pool.h"
#include "controller.h"
#include "67F00.h"
#include "229E0.h"

#include "enhancements/enhancements.h"

#define ROW_SIZE 0x98
#define TEXT_CLASSES 0x29      // trainer classes (row byte 0 - 1)
#define TEXT_NAMES 0x2A        // trainer names (row byte 1 - 1)
#define TEXT_STAGES 0x2C       // the Free Battle stage list's names (entries 32-63)
#define CASTLE_FIRST_GYM 5     // Violet Gym (castle node 1)
#define CASTLE_LAST_GYM 24     // Silver Cave, Red (node 20)
#define CASTLE_ELITE_FOUR 14   // node 10
#define CASTLE_TABLE_R1(gym) (13 + (gym) - CASTLE_FIRST_GYM) // func_8006A73C(0x300, gym, 0)
#define CASTLE_TABLE_R2_OFFSET 27                            // func_8006A73C(0x300, gym, 1)
// The extra trainers' one-row table: a battle-prep table number past the archive's 72 files and the Cup format's ten
// (glc_cups.c, 72-81).
#define DEBUG_TABLE 0x7E
#define MAX_ENTRIES 128
#define VISIBLE_ROWS 12

// Stage names (text file 0x2C, the Free Battle stage list) for the list's group column: 38-46 the Johto gyms in node
// order (VIOLET GYM ... BLACKTHORN CITY), 47-50 ELITE FOUR / WILL ... KAREN, 51 CHAMPION, 52-59 the Kanto leaders in
// node order (VERMILION CITY ... VIRIDIAN CITY), 60 SILVER CAVE; 32 FREE BATTLE (CAL's stage), 37 CLASSROOM (EARL's).
#define STAGE_TEXT_FREE_BATTLE 32
#define STAGE_TEXT_CLASSROOM 37
#define STAGE_TEXT_VIOLET 38
#define STAGE_TEXT_ELITE_FOUR 47
#define STAGE_TEXT_CHAMPION 51

// Battle music of the extra trainers' stages, as the Cup format plays them (glc_cups.c): Free Battle's (69650.c) and
// the Academy's (66DF0.c).
#define MUSIC_FREE_BATTLE_BANK 17
#define MUSIC_FREE_BATTLE_TRACK 0xA
#define MUSIC_ACADEMY_BANK 18
#define MUSIC_ACADEMY_TRACK 0

extern u8 fragment15_ROM_START[];
extern u8 fragment27_ROM_START[];

extern SceneContext67B8C* func_8006A160(s32 arg0, void* arg1, void* arg2);
extern void func_80067930(s32 node, s32* bank, s32* track);
extern s32 func_8006AD10(u16 code, s32 kind, s32 level);
extern s32 func_8006A2F8(u16 value);
extern s32 func_8006A328(u16 value);
extern s32 func_8006A3B8(u16 value);
extern s32 func_8006A400(s32 value);
extern s32 func_8006A444(s32 value);
extern s32 func_8006AB8C(u16 arg0, s32 arg1, s32 arg2);
extern s32 func_8006ABD8(void* arg0);
extern s32 func_8006AC28(s32 value);
extern s32 func_8006AC4C(s32 value);
extern s32 func_8006AC70(void);
extern s32 func_8006ACCC(s32 value);
extern s32 func_8006AE90(s32 value);
extern s32 func_8006AEB4(void);
extern void func_8006A2EC(void);
extern unk_D_8009DF70_2C* func_8006C58C(void);
extern unk_D_8009DF70_2C* func_8006C644(void);

extern void Gfx_InitDisplayListBuffers(s32, s32);
extern void Gfx_FreeDisplayListBuffers(void);
extern u8* func_80047588(s32 flags, s32 side);
extern void func_80047610(void);
extern void func_8004C398(void);
extern s32 func_8004C4B0(s32 table);
extern void func_80008574(void);
extern void func_80008648(void);
extern void func_800086A4(s32 frames);
extern void BgStage_DrawFrame(void);
extern void StageFade_StartFromOpaque(s32);
extern void StageFade_StartFromTransparent(s32);
extern u8 StageContext_GetFadeMode(void);
extern void func_80064D28(void);
extern void func_800226C0(u32 sound);
extern void func_80035424(s32 frames);
extern void Font_EnableTwoCycleTexturing(void);
extern void Font_DisableTwoCycleTexturing(void);
extern void func_80049064(s32 x, s32 y, s32 mode, const char* text);
extern void func_800496A4(s32 a0, s32 a1);
extern void func_8004972C(s32 r, s32 g, s32 b, s32 a);
extern void func_800497E4(s32 r, s32 g, s32 b, s32 a);
extern void func_800498C4(void);
extern void func_800499EC(void);

typedef struct Entry {
    s8 gym;   // castle gym (room 5-24)
    s8 row;   // row in the gym's battle-prep table
    s8 extra; // GLC_EXTRA_* or -1
    u8 klass; // row byte 0: class + 1
    u8 name;  // row byte 1: name + 1
    u8 count; // the gym's row count
} Entry;

static Entry sEntries[MAX_ENTRIES];
static s32 sEntryCount;
static s32 sCursor;
static s32 sTop;
static s32 sRound2;
static s32 sActive;
static Entry sPlaying;

s32 Port_BattleDebug_Active(void) {
    return sActive;
}

// ---- the list ----

static void AddEntry(s32 gym, s32 row, s32 extra, const u8* data, s32 count) {
    Entry* e;
    if (sEntryCount >= MAX_ENTRIES || data == NULL) {
        return;
    }
    e = &sEntries[sEntryCount++];
    e->gym = gym;
    e->row = row;
    e->extra = extra;
    e->klass = data[0];
    e->name = data[1];
    e->count = count;
}

static void BuildList(void) {
    void* archive = BinArchive_Open((void*)(uintptr_t)(u32)func_800356CC(0xB), 0, 1, 0);
    s32 gym, i;
    u8 row[ROW_SIZE];

    sEntryCount = 0;
    for (gym = CASTLE_FIRST_GYM; gym <= CASTLE_LAST_GYM; gym++) {
        // (the archive keeps what func_80004B4C returns: not ours to free)
        u8* table = archive != NULL
                        ? func_80004B4C(archive, CASTLE_TABLE_R1(gym) + (sRound2 ? CASTLE_TABLE_R2_OFFSET : 0))
                        : NULL;
        if (table == NULL) {
            continue;
        }
        for (i = 0; i < table[0]; i++) {
            AddEntry(gym, i, -1, table + 4 + i * ROW_SIZE, table[0]);
        }
    }
    for (i = 0; i < GLC_EXTRA_COUNT; i++) {
        Port_GlcExtra_WriteRow(i, sRound2, row);
        AddEntry(CASTLE_ELITE_FOUR, 0, i, row, 1);
    }
    if (sCursor >= sEntryCount) {
        sCursor = sEntryCount > 0 ? sEntryCount - 1 : 0;
    }
}

static s32 StageTextOf(const Entry* e) {
    if (e->extra >= 0) {
        return e->extra == GLC_EXTRA_CAL ? STAGE_TEXT_FREE_BATTLE : STAGE_TEXT_CLASSROOM;
    }
    if (e->gym < CASTLE_ELITE_FOUR) {
        return STAGE_TEXT_VIOLET + e->gym - CASTLE_FIRST_GYM;
    }
    if (e->gym == CASTLE_ELITE_FOUR) {
        return STAGE_TEXT_ELITE_FOUR + (e->row < 4 ? e->row : 0);
    }
    return STAGE_TEXT_CHAMPION + e->gym - (CASTLE_ELITE_FOUR + 1);
}

static const char* Text(s32 file, s32 entry) {
    const char* t = entry >= 0 ? func_8004C874(file, entry) : NULL;
    return t != NULL ? t : "";
}

static void FillRect(s32 x, s32 y, s32 w, s32 h, u16 rgba5551) {
    gDPPipeSync(D_800D0510++);
    gDPSetCycleType(D_800D0510++, G_CYC_FILL);
    gDPSetRenderMode(D_800D0510++, G_RM_NOOP, G_RM_NOOP2);
    gDPSetFillColor(D_800D0510++, ((u32)rgba5551 << 16) | rgba5551);
    gDPFillRectangle(D_800D0510++, x, y, x + w - 1, y + h - 1);
    gDPPipeSync(D_800D0510++);
}

#define RGBA5551(r, g, b) (u16)((((r) >> 3) << 11) | (((g) >> 3) << 6) | (((b) >> 3) << 1) | 1)

static void Draw(void) {
    s32 i;
    char buf[64];

    BgStage_DrawFrame();
    FillRect(0, 0, 640, 480, RGBA5551(16, 24, 64));
    FillRect(24, 94 + (sCursor - sTop) * 26, 592, 26, RGBA5551(48, 72, 144));

    func_800498C4();
    func_800496A4(16, 0);
    Font_EnableTwoCycleTexturing();
    func_8004972C(0xFF, 0xFF, 0xFF, 0xFF);
    func_800497E4(0, 0, 0xFF, 0xFF);
    func_80049064(320, 30, 1, "Battle Debug");
    Font_DisableTwoCycleTexturing();

    func_8004972C(0xFF, 0xFF, 0xFF, 0xFF);
    snprintf(buf, sizeof buf, "Round %d   (L/R)", sRound2 ? 2 : 1);
    func_80049064(320, 62, 1, buf);
    for (i = 0; i < VISIBLE_ROWS && sTop + i < sEntryCount; i++) {
        const Entry* e = &sEntries[sTop + i];
        s32 y = 98 + i * 26;
        if (sTop + i == sCursor) {
            func_8004972C(0xFF, 0xFF, 0, 0xFF);
        } else {
            func_8004972C(0xFF, 0xFF, 0xFF, 0xFF);
        }
        func_80049064(40, y, 0, Text(TEXT_STAGES, StageTextOf(e)));
        func_80049064(330, y, 0, Text(TEXT_CLASSES, e->klass - 1));
        func_80049064(610, y, 2, Text(TEXT_NAMES, e->name - 1));
    }
    func_8004972C(0xC0, 0xC0, 0xC0, 0xFF);
    snprintf(buf, sizeof buf, "%d / %d    A: Battle   B: Back", sEntryCount > 0 ? sCursor + 1 : 0, sEntryCount);
    func_80049064(320, 420, 1, buf);
    func_800499EC();
    func_80008648();
}

// fragment 68's menu states: 0 fading in, 1 picking, 2 fading out, 3 done.
static s32 Update(s32 state, s32* picked) {
    ControllerState* pad = D_80087200;
    s32 previous = sCursor;
    s32 leaving = 0;

    switch (state) {
    case 0:
        if (StageContext_GetFadeMode() == 0) {
            state = 1;
        }
        break;
    case 1:
        if (pad->buttonsPressed & (L_TRIG | R_TRIG)) {
            sRound2 ^= 1;
            BuildList();
            func_800226C0(1);
        }
        if (sEntryCount > 0) {
            if (pad->buttonsRepeat & U_JPAD) {
                sCursor = sCursor > 0 ? sCursor - 1 : sEntryCount - 1;
            }
            if (pad->buttonsRepeat & D_JPAD) {
                sCursor = sCursor + 1 < sEntryCount ? sCursor + 1 : 0;
            }
            if (pad->buttonsRepeat & L_JPAD) {
                sCursor = sCursor >= VISIBLE_ROWS ? sCursor - VISIBLE_ROWS : 0;
            }
            if (pad->buttonsRepeat & R_JPAD) {
                sCursor = sCursor + VISIBLE_ROWS < sEntryCount ? sCursor + VISIBLE_ROWS : sEntryCount - 1;
            }
        }
        if (previous != sCursor) {
            func_800226C0(1);
        }
        if ((pad->buttonsPressed & A_BUTTON) && sEntryCount > 0) {
            *picked = 1;
            leaving = 1;
            func_800226C0(2);
            func_80035424(15); // the music fades out with the screen, as the main menu's does (fragment17): the
                               // team entry's Audio_SetModeBlocking waits for it to end
        } else if (pad->buttonsPressed & B_BUTTON) {
            *picked = 0;
            leaving = 1;
            func_800226C0(3);
        }
        if (leaving) {
            state = 2;
            StageFade_StartFromTransparent(5);
        }
        break;
    case 2:
        if (StageContext_GetFadeMode() == 1) {
            state = 3;
        }
        break;
    }
    if (sCursor < sTop) {
        sTop = sCursor;
    } else if (sCursor >= sTop + VISIBLE_ROWS) {
        sTop = sCursor - VISIBLE_ROWS + 1;
    }
    return state;
}

// The picker, set up as fragment 68 sets up the debug menu. 1: sPlaying holds the trainer to fight.
static s32 Pick(void) {
    StageContextRecord* config;
    s32 state = 0;
    s32 picked = 0;

    main_pool_push_state(0x64626274); // 'dbbt'
    Gfx_InitDisplayListBuffers(0x10000, 0);
    config = StageContext_Allocate(1, 0, 2, 0, 2, 1);
    func_8004C09C(3);
    func_8004C4B0(TEXT_CLASSES);
    func_8004C4B0(TEXT_NAMES);
    func_8004C4B0(TEXT_STAGES);
    func_80047588(0x1B, 0);
    func_80006148(D_80087200);
    func_80008514(config);
    BuildList();
    func_800086A4(2);
    StageFade_StartFromOpaque(5);
    do {
        func_80064D28();
        Draw();
        state = Update(state, &picked);
    } while (state != 3);
    if (picked) {
        sPlaying = sEntries[sCursor];
    }
    func_80008574();
    func_80006158();
    func_80047610();
    func_8004C398();
    Gfx_FreeDisplayListBuffers();
    main_pool_pop_state(0x64626274);
    return picked;
}

// ---- the battle ----

// Battle prep's table load (fragment20_1280F0.c): the extra trainer's one-row table, else the castle's own (through
// the Cup format's loader, which leaves the game's files alone).
void* Port_BattleDebug_LoadTable(void* archive, s32 file) {
    u8* table;
    if (!sActive || file != DEBUG_TABLE || sPlaying.extra < 0) {
        return Port_GlcCup_LoadTable(archive, file);
    }
    // a count byte (+ 3 pad), the row, then a 0xFF row like the game's tables; from battle prep's pool state
    table = main_pool_alloc(4 + 2 * ROW_SIZE, 0);
    if (table == NULL) {
        return NULL;
    }
    memset(table, 0, 4);
    memset(table + 4 + ROW_SIZE, 0xFF, ROW_SIZE);
    table[0] = 1;
    Port_GlcExtra_WriteRow(sPlaying.extra, sRound2, table + 4);
    return table;
}

static s32 StageOf(const Entry* e, s32 battle) {
    if (e->extra >= 0) {
        return Port_GlcExtra_Stage(e->extra);
    }
    return func_8006AD10(0x300, e->gym, battle);
}

static void StartMusic(const Entry* e, s32 battle, s32 bank, s32 track) {
    if (e->extra == GLC_EXTRA_CAL) {
        Audio_SetModeBlocking(8, MUSIC_FREE_BATTLE_BANK, MUSIC_FREE_BATTLE_TRACK);
    } else if (e->extra >= 0) {
        Audio_SetModeBlocking(8, MUSIC_ACADEMY_BANK, MUSIC_ACADEMY_TRACK);
    } else if (track != -1) {
        Audio_SetModeBlocking(8, bank, battle + track);
    } else {
        Audio_SetModeBlocking(8, bank, battle + 1);
    }
}

// The castle driver's states 3-8 (67F00.c) for one trainer; 0 ends.
static void Play(const Entry* e) {
    SceneConfig67B8C config = *(SceneConfig67B8C*)&D_8009DF10;
    SceneContext67B8C* context;
    u8 save[0x28];
    u8 teams[0x210];
    s32 state = 3;
    s32 bank = 0, track = -1;
    void* arg;

    main_pool_push_state(0x62747063);
    sActive = 1;
    context = func_8006A160(1, save, teams);
    func_8006A444(6);
    func_8006AC28(0);
    func_8006ABD8(&config);
    func_8006A3B8(0x300);
    func_8006B7D8(0);
    if (sRound2) {
        func_8006A2F8(1);
    } else {
        func_8006A328(1);
    }
    // the room, its battle-prep table and its music, as func_80067AE0 does for a map node (gym = node + 4)
    func_8006A400(e->gym);
    func_8006AB8C(0x300, e->gym, sRound2);
    func_80067930(e->gym - 4, &bank, &track);
    if (e->extra >= 0) {
        context->unk_10 = DEBUG_TABLE;
    }
    func_8006AC4C(e->extra >= 0 ? 0 : e->row);
    fprintf(stderr, "[battle-debug] gym %d row %d extra %d round %d table %d\n", e->gym, e->row, e->extra,
            sRound2 + 1, context->unk_10);

    do {
        main_pool_push_state(0x62746C70);
        switch (state) {
        case 3: // team entry
            func_8006A180();
            Audio_SetModeBlocking(7, 0, 0);
            arg = func_8006B928();
            state = 0;
            if (arg != NULL) {
                Fragment_Load((((u32)D_81700000 & 0x0FF00000) >> 20) - 0x10, fragment18_ROM_START, fragment19_ROM_START);
                Fragment_Load((((u32)D_81600000 & 0x0FF00000) >> 20) - 0x10, fragment11_ROM_START, fragment12_ROM_START);
                if (Fragment_LoadAndCall((((u32)D_81300000 & 0x0FF00000) >> 20) - 0x10, fragment14_ROM_START,
                                         fragment15_ROM_START, 0, (uintptr_t)arg) == 1) {
                    state = 4;
                }
            }
            break;
        case 4: // battle prep (the trainer's greeting)
            Audio_SetModeBlocking(9, 0, 0);
            state = 5;
            if (func_8006C58C() != 0) {
                Fragment_LoadAndCall((((u32)D_82600000 & 0x0FF00000) >> 20) - 0x10, fragment20_ROM_START,
                                     fragment21_ROM_START, 1, (uintptr_t)context->unk_2C);
                func_8006AC4C(*(s16*)((u8*)context->unk_2C + 0x88));
                func_8006ACCC(*(s16*)((u8*)context->unk_2C + 0x8A));
                func_8006AE90(StageOf(e, func_8006AC70()));
            }
            break;
        case 5: // order select
            arg = func_8006BAC4();
            if (arg != NULL) {
                Fragment_Load((((u32)D_84200000 & 0x0FF00000) >> 20) - 0x10, fragment80_ROM_START, fragment81_ROM_START);
                Fragment_Load((((u32)D_81600000 & 0x0FF00000) >> 20) - 0x10, fragment11_ROM_START, fragment12_ROM_START);
                state = Fragment_LoadAndCall((((u32)D_81400000 & 0x0FF00000) >> 20) - 0x10, fragment12_ROM_START,
                                             fragment13_ROM_START, 0, (uintptr_t)arg) == 1
                            ? 6
                            : 3;
            }
            break;
        case 6: { // the battle
            s32 kind = func_8006AEB4();
            func_80026938(kind);
            state = 8;
            StartMusic(e, func_8006AC70(), bank, track);
            Audio_RequestIfChanged(0x5A);
            Fragment_Load((((u32)D_81100000 & 0x0FF00000) >> 20) - 0x10, fragment27_ROM_START, fragment28_ROM_START);
            if (kind >= 0) {
                Fragment_LoadAndCall((((u32)D_84100000 & 0x0FF00000) >> 20) - 0x10, fragment79_ROM_START,
                                     fragment80_ROM_START, kind, (uintptr_t)func_8006C664());
            }
            break;
        }
        case 8: // after the battle
            Audio_SetModeBlocking(0xA, 0, 0);
            state = 0;
            if (func_8006C644() != 0) {
                s32 result = Fragment_LoadAndCall((((u32)D_82600000 & 0x0FF00000) >> 20) - 0x10,
                                                  fragment20_ROM_START, fragment21_ROM_START, 2,
                                                  (uintptr_t)context->unk_2C);
                if (Port_Enh_GlcContinuesMode() != 0) {
                    func_8006B7D8(*(s16*)((u8*)context->unk_2C + 0x8C));
                }
                fprintf(stderr, "[battle-debug] after the battle: %d\n", result);
                if (result == 1 || result == 6) { // Continue (Continues in the Gym Leader Castle): the same battle
                    state = 4;
                }
            }
            break;
        }
        main_pool_pop_state(0x62746C70);
    } while (state != 0);
    func_8006A2EC();
    sActive = 0;
    main_pool_pop_state(0x62747063);
    Audio_SetModeBlocking(2, 0, 0); // the debug menu's (Game_Thread state 11)
}

void Port_BattleDebug_Run(void) {
    while (Pick()) {
        Play(&sPlaying);
    }
}
