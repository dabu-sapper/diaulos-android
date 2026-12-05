#include "global.h"
#include "44E70.h"
#include "47580.h"
#include "4EE50.h"
#include "audio_cue_dispatch.h"
#include "35D60.h"
#include "38A00.h"
#include "39C70.h"
#include "3A00.h"
#include "3D630.h"
#include "3FBE0.h"
#include "40600.h"
#include "3280.h"
#include "4F800.h"
#include "4CC20.h"
#include "7A50.h"
#include "fragment17.h"
#include "port_endian.h" // PORT
#include "229E0.h" // PORT: S1_GraphNode
extern void *D_80087200; // PORT: declaration kept from the port branch (merge)


// The constructor enumerates 100 rectangle names for each clipping buffer.

// func_8220AA54 initializes enabled in six consecutive 28-byte records.
// PORT: D_8220DEF4 is a view of the loaded image (fragment17.h)
// Loader-cleared transition record at 0x822106B0 (a .bss static, pinned in
// datamig_bss.ld; +0x20/+0x22 are cleared by func_82208EB0). The scene's state machine
// value is at +2 (also read as D_822106B2); func_82209360 sets the 0x14/0x18
// scales and the 0x1E screen position when its zoom finishes.
// PORT: F17TransitionRecord is in fragment17.h; the record is the single owner of D_822106B0..D_822106D7
F17TransitionRecord sTransitionRecord;
// PORT: extern s16 D_822106CC, D_822106CE; (now fields of sTransitionRecord, fragment17.h)
extern void func_800226C0(u32 arg0); // PORT: as defined in src/audio_cue_dispatch.c
// PORT: Vec3f_SetComponentsDuplicate is declared in 229E0.h
extern void func_800503A4(UiNode *arg0); // PORT: as defined in src/4F800.c

// Declarations shared with fragment17_1162A0.c (one object before the split).
// PORT: Gfx_AllocDisplayList is declared in port_types.h
extern Gfx *Gfx_AllocDisplayList(s32);

extern u8 StageContext_GetFadeMode(void); // PORT: as defined in src/8470.c
extern u8 StageContext_GetFadeMode(void); // PORT: as defined in src/8470.c
extern s32 StageFade_StartFromTransparent(s32 duration); // PORT: as defined in src/8470.c
// PORT: func_800071A4 is declared in port_types.h
// PORT: func_8004C990 is declared in port_types.h
// PORT: func_8004D690 is declared in port_types.h
extern UiNode *func_8005049C(UiNode *arg0, s32 arg1); // PORT: as defined in src/4F800.c
extern s32 func_80054E10(u16 *arg0);// PORT: as defined in game/src/517E0.c
extern s32 func_800562B8(s32);
extern s32 Fragment17_OptionColorCallback(s32, void *);
extern s32 func_82205C14(s32, void *);
// PORT: main_pool_get_available is declared in main_pool.h
extern u32 func_800060E8(void);
// PORT: MainPool_AllocState is declared in main_pool.h
// PORT: func_8004C874 is declared in port_types.h

extern void BgStage_DrawFrame();
extern void Geo_RenderRootNode(u8 *node);// PORT: as defined in game/src/39C70.c
// PORT: MainPool_FinalizeAllocation is declared in main_pool.h
extern void StageContext_SetClearColor(u16);
extern void Gfx_SetScissorRect(Gfx **, s16, s16, s16, s16);
extern s32 func_80008648(void); // PORT: as defined in src/8470.c
extern void func_800225C4(s32);
extern void func_80035424(s32);
// PORT: func_80037E3C is declared in 229E0.h
extern void GeoRender_ApplyMaterialState(void);
// PORT: func_8003F018 is declared in port_types.h
extern void func_800459AC(u8 *, s32, s32, u32, u32, s32, s32, s32, s32, s32, s32, s32, s32);
extern void func_800468A0(u8 *arg0);
extern void func_800495BC(s32 arg0, s32 arg1, const char *arg2, ...); // PORT: as defined in src/47580.c
extern void func_800495F8(s32 x, s32 y, s32 mode, const char *format, ...); // PORT: as defined in src/47580.c
extern void func_800496A4(s32, s32);
extern void func_8004972C(s32, s32, s32, s32);
extern void func_800497E4(s32, s32, s32, s32);
extern void func_800498C4(void);
extern void func_800499EC(void);
extern s32 func_8004C8C0(u16 arg0); // PORT: as defined in src/4CC20.c
extern void func_8005053C(UiImageNode *arg0, u8 *arg1); // PORT: as defined in src/4F800.c
extern void func_80050578(UiImageNode *arg0, void *arg1); // PORT: as defined in src/4F800.c
extern void func_8005487C(u8 *);
extern void func_81600F0C(u8 *arg0, s16 arg1, s16 arg2, s16 arg3, s16 arg4); // PORT: as defined in src/fragments/menu_widget_library/fragment11_D7BC0.c
extern void Fragment17_InitFadeState(void);
extern void func_8220B7A0(s16, s16, u8 *, u8 *);
extern void func_8220B984();
extern void func_8220BF68(void *arg0); // PORT: as defined in src/fragments/area_select/fragment17_11B210.c
extern void func_8220D560();
s32 func_82208EB0(void *arg0) {
    F17TransitionRecord *rec = &sTransitionRecord;
    s32 idx = ((S1_unk_D_86002F58_004_000 *)arg0)->unk_000.unk_14;
    Fragment17ChoiceEntry *e;

    if (idx == 0) {
        rec->transition.unk_02 = 0;
        rec->unk_06 = 0;
        if (rec->unk_00 < 0) {
            rec->transition.state = 0;
            rec->unk_08 = 1;
        } else {
            rec->transition.state = 3;
            rec->unk_08 = rec->unk_00;
        }
        *(s16 *)&rec->unk_0A[0] = -1;
        *(s16 *)&rec->unk_0A[4] = 0;
        *(s16 *)&rec->unk_0A[6] = 0;
        rec->unk_14 = 0.75f;
        rec->unk_18 = 0.75f;
        e = &D_8220DEF4[rec->unk_08];
        if ((s32)Port_ReadBE32((u8 *)e + 8) /* PORT: unk_04 is big-endian bytes */ != 0) {
            rec->unk_06 |= 1;
        } else {
            rec->unk_06 &= ~1;
        }
        (&sTransitionRecord.unk_1C)[0] = (s16)Port_ReadBE16((u8 *)e + 0xC) /* PORT: unk_04 is big-endian bytes */;
        if (rec->unk_00 < 0) {
            (&sTransitionRecord.unk_1C)[1] = -0x20;
        } else {
            (&sTransitionRecord.unk_1C)[1] = (s16)Port_ReadBE16((u8 *)e + 0xE) /* PORT: unk_04 is big-endian bytes */;
        }
        rec->unk_20 = 0;
        rec->unk_22 = 0;
    }
    ((Fragment17TransitionModelRecord *)arg0)->unk_16C = func_8004C990( // PORT: arg0 is the record's model (offset 0)
        D_8220DEE0[idx][0], D_8220DEE0[idx][1]);
}

// PORT: extern s16 D_822106D4; (now fields of sTransitionRecord, fragment17.h)
// Moves the menu selection (sTransitionRecord.unk_08) in direction arg0 and starts the
// transition when it changes. Writing the record through a local pointer gives retail's
// per-access `lui` (shared for the +2/+4 pair) instead of a hoisted base register.
void func_82209000(s32 arg0) {
    s16 prev = sTransitionRecord.unk_08;
    Fragment17ChoiceEntry *cur = &D_8220DEF4[sTransitionRecord.unk_08];
    Fragment17ChoiceEntry *nw;
    s16 n;
    F17TransitionRecord *rec = &sTransitionRecord;

    switch (arg0) {
    case 0:
        n = (s16)Port_ReadBE16((u8 *)cur + 0x14) /* PORT: unk_04 is big-endian bytes */;
        if (n >= 0 && D_8220DEF4[n].enabled != 0) {
            rec->unk_08 = n;
        }
        break;
    case 1:
        n = (s16)Port_ReadBE16((u8 *)cur + 0x16) /* PORT: unk_04 is big-endian bytes */;
        if (n >= 0 && D_8220DEF4[n].enabled != 0) {
            rec->unk_08 = n;
        }
        break;
    case 2:
        n = (s16)Port_ReadBE16((u8 *)cur + 0x18) /* PORT: unk_04 is big-endian bytes */;
        if (n >= 0 && D_8220DEF4[n].enabled != 0) {
            rec->unk_08 = n;
        }
        break;
    case 3:
        n = (s16)Port_ReadBE16((u8 *)cur + 0x1A) /* PORT: unk_04 is big-endian bytes */;
        if (n >= 0 && D_8220DEF4[(s16)Port_ReadBE16((u8 *)cur + 0x18) /* PORT: unk_04 is big-endian bytes */].enabled != 0) {
            rec->unk_08 = n;
        }
        break;
    }
    if (prev != rec->unk_08) {
        nw = &D_8220DEF4[rec->unk_08];
        rec->transition.state = 4;
        rec->transition.unk_02 = 0;
        if ((s32)Port_ReadBE32((u8 *)nw + 8) /* PORT: unk_04 is big-endian bytes */ == 0) {
            rec->unk_06 &= ~1;
        } else {
            rec->unk_06 |= 1;
        }
        *(unk_func_8220AC64_pair *)&sTransitionRecord.unk_24 = *(unk_func_8220AC64_pair *)&sTransitionRecord.unk_1C;
        if ((s32)Port_ReadBE32((u8 *)cur + 4) /* PORT: unk_04 is big-endian bytes */ != 0 || (s32)Port_ReadBE32((u8 *)nw + 4) /* PORT: unk_04 is big-endian bytes */ != 0) {
            func_800226C0(0x34);
        } else {
            func_800226C0(1);
        }
    }
}

f32 func_822091E0(f32 arg0) {
    return 1.5f - arg0;
}

extern void func_8220BC7C(s32, s32);
void func_822091F0(void) {
    s32 pad[5]; // FAKE: places the `done` spill at 0x18 in the 0x38 frame
    F17TransitionState *transition;
    F17TransitionRecord *record;
    s32 done;
    s16 *state;
    f32 frame;
    f32 position;
    f32 limit;
    f32 width;
    f32 scale;

    transition = &sTransitionRecord.transition;
    record = &sTransitionRecord;
    state = (s16 *)&sTransitionRecord;
    state[2]++;
    done = 0;
    frame = state[2];
    scale = frame * D_8220DEF0;
    width = 35.0f;
    limit = 320.0f + width;
    position = frame * scale + -32.0f;
    scale = limit - width * 0.4f;
    if (position > scale) {
        position = scale;
        done = 1;
    }
    record->unk_1E = (position > 0.0f ? 0.5f : -0.5f) + position;
    // Clamped directly in the record: uopt keeps unk_18 in a register and writes
    // it back in the call's delay slot.
    record->unk_18 = (limit - position) / 35.0f * 0.75f;
    if (record->unk_18 > 0.75f) {
        record->unk_18 = 0.75f;
    }
    record->unk_14 = func_822091E0(record->unk_18);
    record->unk_20 = 0;
    record->unk_22 = 0;
    if (done) {
        transition->state = 2;
        transition->unk_02 = 0;
        func_8220BC7C(record->unk_1C, record->unk_1E);
        func_800226C0(0x36);
    }
}

// PORT: extern s16 D_822106B4, D_822106BE; (now fields of sTransitionRecord, fragment17.h)
void func_82209360(void) {
    F17TransitionState *transition;
    f32 *scales;
    s32 done;
    s16 *state;
    f32 progress;
    f32 scale;
    f32 width;
    f32 position;
    F17TransitionRecord *record;
    transition = &sTransitionRecord.transition;
    record = &sTransitionRecord;
    scales = ((f32 *)&sTransitionRecord);
    state = (s16 *)&sTransitionRecord;
    state[2]++;
    done = 0;
    if (state[2] >= 2) {
        width = sTransitionRecord.transition.unk_02 - 2;
        progress = width / 5.0f;
        if (progress >= 1.0f) {
            progress = 1.0f;
            done = 1;
        }
        scale = (0.6f * progress + 0.4f) * 0.75f;
        scales[6] = scale;
        scales[5] = func_822091E0(scale);
        width = 35.0f;
        position = 320.0f + width - scales[6] * width;
        ((s16 *)scales)[15] = (position > 0.0f ? 0.5f : -0.5f) + position;
        if (done) {
            transition->state = 3;
            transition->unk_02 = 0;
            (*(s16 *)&sTransitionRecord.unk_0A[4]) = 0;
            scales[5] = 0.75f;
            record->unk_18 = 0.75f;
            record->unk_1E = 320;
        }
    }
}

// PORT: extern s16 D_822106D4; (now fields of sTransitionRecord, fragment17.h)
// Idle animation and input for the transition menu: bobs the record's scale
// (state[6]/unk_14), sways the cursor (unk_1C/1E by unk_20/22) and handles A/B
// and the D-pad.
void func_822094C4(void) {
    s16 *state;
    f32 r;
    Fragment17ChoiceEntry *entry;
    s16 a;
    u16 btn;
    s32 pad; // FAKE
    s32 sel;
    f32 r2;
    F17TransitionRecord *rec;

    rec = &sTransitionRecord;
    state = (s16 *)&sTransitionRecord;
    entry = &D_8220DEF4[state[4]];
    state[7] += 0x1800;
    ((f32 *)state)[6] = (D_80087E50[(u16)state[7] >> 4] * 0.20000005f + 1.0f) * 0.75f;
    r2 = func_822091E0(((f32 *)state)[6]);
    a = *(s16 *)&rec->unk_0A[6] + 0x1000;
    rec->unk_14 = r2;
    r = D_80087E50[(u16)a >> 4] * 10.0f;
    *(s16 *)&rec->unk_0A[6] = a;
    if (!(rec->unk_06 & 1)) {
        r = 0 - r;
    }
    rec->unk_20 = (r > 0.0f ? 0.5f : -0.5f) + r;
    rec->unk_1C = (s16)Port_ReadBE16((u8 *)entry + 0xC) /* PORT: BE */ + rec->unk_20;
    r2 = D_80087E50[*(u16 *)&rec->unk_0A[6] >> 4] * 10.0f;
    rec->unk_22 = -(s32)(s16)(s32)((r2 > 0.0f ? 0.5f : -0.5f) + r2);
    rec->unk_1E = (s16)Port_ReadBE16((u8 *)entry + 0xE) /* PORT: BE */ + rec->unk_22;
    if (*(s16 *)&rec->unk_0A[0] == -1) {
        do { btn = *(u16 *)((u8 *)D_80087200 + 8); } while (0); // FAKE
        if (btn & 0x8000) {
            sel = 0;
            switch (rec->unk_08) {
                case 0:
                    *(s16 *)&rec->unk_0A[0] = rec->unk_08;
                    func_800226C0(0xA3);
                    break;
                case 1:
                    sel = 1;
                    func_800226C0(0x37);
                    break;
                case 2:
                    sel = 1;
                    func_800226C0(0x38);
                    break;
                default:
                    sel = 1;
                    func_800226C0(0x37);
                    break;
            }
            if (sel) {
                rec->transition.state = 5;
                rec->transition.unk_02 = 0;
                *(Vec2s *)&sTransitionRecord.unk_24 = *(Vec2s *)&rec->unk_1C;
                rec->unk_14 = 0.75f;
                rec->unk_18 = 0.75f;
            }
        } else if (btn & 0x4000) {
            *(s16 *)&rec->unk_0A[0] = -2;
            func_800226C0(3);
        } else if (*(u16 *)((u8 *)D_80087200 + 0xC) & 0x800) {
            func_82209000(0);
        } else if (*(u16 *)((u8 *)D_80087200 + 0xC) & 0x400) {
            func_82209000(1);
        } else if (*(u16 *)((u8 *)D_80087200 + 0xC) & 0x200) {
            func_82209000(2);
        } else if (*(u16 *)((u8 *)D_80087200 + 0xC) & 0x100) {
            func_82209000(3);
        }
    }
}

// PORT: extern s16 D_822106C0, D_822106D4; (now fields of sTransitionRecord, fragment17.h)
// Lerps the transition record's position (unk_1C/1E) from the saved start point
// D_822106D4/D_822106D6 toward the entry's target over five frames. FAKE forms
// reproduce retail's load order: D_822106D6 is read through the record base
// (0x822106B0 + 0x26) so it stays after the unk_1C store.
void func_8220980C(void) {
    s16 *state = (s16 *)&sTransitionRecord;
    s16 *entry;
    s16 *pt; // FAKE: second name for sTransitionRecord.unk_24
    s32 z = 0; // FAKE: zero index
    F17TransitionRecord *rec = &sTransitionRecord;
    f32 progress;
    f32 v;
    f32 v2;

    entry = (s16 *)&D_8220DEF4[state[4]];
    state[2]++;
    pt = &sTransitionRecord.unk_24;
    if (state[2] < 5) {
        progress = sTransitionRecord.transition.unk_02 / 5.0f;
        v = ((s16)Port_ReadBE16(&entry[6]) - ((Vec2s *)&sTransitionRecord.unk_24)->x) * progress + ((Vec2s *)pt)->x;
        (&sTransitionRecord)[z].unk_1C = ((v > 0.0f) ? 0.5f : -0.5f) + v;
        v2 = *(s16 *)((u8 *)rec + 0x26) + ((s16)Port_ReadBE16(&entry[7]) - *(s16 *)((u8 *)rec + 0x26)) * progress;
        (&sTransitionRecord)[z].unk_1E = ((v2 > 0.0f) ? 0.5f : -0.5f) + v2;
    } else {
        rec->transition.state = 3;
        rec->transition.unk_02 = 0;
        (*(s16 *)&sTransitionRecord.unk_0A[6]) = 0;
        rec->unk_1C = (s16)Port_ReadBE16(&entry[6]);
        rec->unk_1E = (s16)Port_ReadBE16(&entry[7]);
    }
}

// Moves the transition record's position (unk_1C/1E) from D_822106D4/D6 toward the
// selected entry's corner over five frames, then snaps it and starts state 6.
void func_82209974(void) {
    s16 *state = (s16 *)&sTransitionRecord;
    F17TransitionRecord *rec = &sTransitionRecord;
    Fragment17ChoiceEntry *entry;
    s16 tx;
    f32 progress;
    f32 x;
    f32 y;

    entry = &D_8220DEF4[state[4]];
    state[2]++;
    if (((u16 *)state)[3] & 1) {
        tx = (s16)Port_ReadBE16(&entry->unk_04[8]) /* PORT: BE */ - 16;
    } else {
        tx = (s16)Port_ReadBE16(&entry->unk_04[8]) /* PORT: BE */ + 16;
    }
    if (sTransitionRecord.transition.unk_02 < 5) {
        progress = sTransitionRecord.transition.unk_02 / 5.0f;
        x = state[18] + (tx - state[18]) * progress;
        state[14] = (x > 0.0f ? 0.5f : -0.5f) + x;
        y = state[19] + ((s16)Port_ReadBE16(&entry->unk_04[10]) /* PORT: BE */ + 16 - state[19]) * progress;
        state[15] = (y > 0.0f ? 0.5f : -0.5f) + y;
        sTransitionRecord.unk_20 = (s32)((x > 0.0f ? 0.5f : -0.5f) + x) - state[18];
        sTransitionRecord.unk_22 = (s32)((y > 0.0f ? 0.5f : -0.5f) + y) - (s16)Port_ReadBE16(&entry->unk_04[10]) /* PORT: BE */;
    } else {
        rec->transition.state = 6;
        rec->transition.unk_02 = 0;
        rec->unk_1C = tx;
        rec->unk_1E = (s16)Port_ReadBE16(&entry->unk_04[10]) /* PORT: BE */ + 16;
        *(unk_func_8220AC64_pair *)&sTransitionRecord.unk_24 = *(unk_func_8220AC64_pair *)&sTransitionRecord.unk_1C;
    }
}

// Second half of the selection transition: lerps the record position toward the
// selected entry's rect, snaps it into state 7 on the fifth frame, then sets the
// zoom scale (C4/C8) from the remaining distance. The `x < 0` int literal makes
// IDO load a fresh 0.0f as retail does, and the (s32) round casts give retail's
// t-register rotation.
void func_82209BA4(void) {
    s16 *state = (s16 *)&sTransitionRecord;
    F17TransitionRecord *rec = &sTransitionRecord;
    s16 *choice;
    f32 progress;
    f32 base;
    f32 target;
    f32 x;
    f32 y;
    f32 scale;
    f32 factor;
    s32 n;

    choice = (s16 *)&D_8220DEF4[state[4]];
    state[2]++;
    if (state[2] >= 5) {
        n = sTransitionRecord.transition.unk_02 - 5;
        progress = n / 5.0f;
        target = (s16)Port_ReadBE16(&choice[8]) + (s16)Port_ReadBE16(&choice[6]);
        base = state[18];
        x = (target - base) * progress + base;
        state[14] = (x > 0.0f ? 0.5f : -0.5f) + x;
        y = state[19] + ((s16)Port_ReadBE16(&choice[7]) + (s16)Port_ReadBE16(&choice[9]) - state[19]) * progress;
        state[15] = (y > 0.0f ? 0.5f : -0.5f) + y;
        sTransitionRecord.unk_20 = (s32)((x > 0.0f ? 0.5f : -0.5f) + x) - state[18];
        sTransitionRecord.unk_22 = (s32)((y > 0.0f ? 0.5f : -0.5f) + y) - (s16)Port_ReadBE16(&choice[7]);
        if (n == 5) {
            rec->transition.state = 7;
            rec->transition.unk_02 = 0;
            rec->unk_1C = target;
            rec->unk_1E = (s16)Port_ReadBE16(&choice[9]) + (s16)Port_ReadBE16(&choice[7]);
            (*(s16 *)&sTransitionRecord.unk_0A[0]) = rec->unk_08;
        }
        x = target - sTransitionRecord.unk_1C; // distance left
        if (x < 0) {
            x = -x;
        }
        scale = (x / 40.0f + 0.4f) * 0.75f;
        if (scale > 0.75f) {
            scale = 0.75f;
        }
        rec->unk_14 = scale;
        base = func_822091E0(scale);
        scale = sTransitionRecord.unk_14;
        factor = 1.0f - 0.9f * progress;
        scale *= factor;
        sTransitionRecord.unk_18 = base * factor;
        rec->unk_14 = scale;
    }
}

void func_82209E90(void) {
    ((f32 *)&sTransitionRecord)[5] = 0.0f;
    ((f32 *)&sTransitionRecord)[6] = 0.0f;
}

s32 func_82209EA8(void) {
    switch (sTransitionRecord.transition.state) {
        case 0:
            break;
        case 1:
            func_822091F0();
            break;
        case 2:
            func_82209360();
            break;
        case 3:
            func_822094C4();
            break;
        case 4:
            func_8220980C();
            break;
        case 5:
            func_82209974();
            break;
        case 6:
            func_82209BA4();
            break;
        case 7:
            func_82209E90();
            break;
    }
}

s32 func_82209F50(void *arg0) {
    s32 pad[4]; // FAKE: reserves the 0x38-byte frame, as in sibling func_8220A098.
    f32 fade;
    f32 x;
    f32 y;

    fade = 1.0f - (f32)(320 - sTransitionRecord.unk_1E) / 360.0f;
    if (fade < 0.001f) {
        fade = 0.0f;
    } else if (1.0f < fade) {
        fade = 1.0f;
    }
    x = sTransitionRecord.unk_14 * fade;
    y = sTransitionRecord.unk_18 * fade;
    if (sTransitionRecord.unk_06 & 1) {
        x = 0.0f - x;
    }
    Vec3f_SetComponentsDuplicate((f32 *)&((S1_unk_D_86002F58_004_000 *)arg0)->unk_024.x, (f32)sTransitionRecord.unk_1C - 320.0f, 240.0f - (f32)(sTransitionRecord.unk_22 + 0x15E), -579.0f);
    Vec3f_SetComponentsDuplicate((f32 *)&((S1_unk_D_86002F58_004_000 *)arg0)->unk_030.x, x, y, 1.0f);
}

// Sets the vectors at arg0 + 0x24 to the screen point (D_822106CC, D_822106CE) relative to the
// 640x480 center at depth -579, and at arg0 + 0x30 to (x, D_822106C8, 1), where x is
// D_822106B0[5], negated when bit 0 of the halfword at D_822106B0 + 6 is set.
s32 func_8220A098(void *arg0) {
    s32 pad[4]; // FAKE: reserves the 0x30-byte frame; diff score 58 without it.
    f32 x;

    x = ((f32 *)&sTransitionRecord)[5];
    if (*(u16 *)((u8 *)&sTransitionRecord + 6) & 1) {
        x = 0.0f - x;
    }
    Vec3f_SetComponentsDuplicate((f32 *)&((S1_unk_D_86002F58_004_000 *)arg0)->unk_024.x, sTransitionRecord.unk_1C - 320.0f, 240.0f - sTransitionRecord.unk_1E, -579.0f);
    Vec3f_SetComponentsDuplicate((f32 *)&((S1_unk_D_86002F58_004_000 *)arg0)->unk_030.x, x, sTransitionRecord.unk_18, 1.0f);
}

s32 func_8220A154(s32 arg0, void *arg1) { s32 flag = (s32)(intptr_t)((S1_GraphNode *)arg1)->unk_14; /* PORT: typed (the geo command's parameter word) */ switch (arg0) { case 0: func_82208EB0(arg1); break; case 2: if (flag == 0) { func_82209EA8(); func_82209F50(arg1); } else { func_8220A098(arg1); } break; } return 0; }

void func_8220A1C4(void *texture) { // PORT: a pointer (was s32)
    s32 alpha;
    s32 strip_count;
    Vtx *vertices;
    u8 *image;
    s32 width;
    s32 remaining_height;
    s32 index;
    s32 strip_height;
    s32 y;
    f32 fade;
    f32 alpha_value;
    f32 rounding;
    s32 left_x;
    s32 right_x;
    s32 pixel_offset;
    s16 bottom_y;
    s16 texture_t;

    strip_count = 1;
    vertices = (Vtx *)Gfx_AllocDisplayList(strip_count * 4 * sizeof(Vtx));
    width = ((Fragment17TextureHeader *)texture)->width;
    remaining_height = ((Fragment17TextureHeader *)texture)->height;
    y = remaining_height / 2;
    image = func_8004CA60((u8 *)texture);
    if (vertices != NULL) {
        fade = 1.0f - (f32)(320 - sTransitionRecord.unk_1E) / 200.0f;
        if (fade < 0.001f) {
            fade = 0.0f;
        } else if (fade > 1.0f) {
            fade = 1.0f;
        }
        alpha_value = 255.0f * fade;
        if (alpha_value > 0.0f) {
            rounding = 0.5f;
        } else {
            rounding = -0.5f;
        }
        gSPDisplayList(D_800D0510++, D_8220DEB0);
        alpha = (s32)(rounding + alpha_value);
        gDPSetEnvColor(D_800D0510++, 255, 255, 255, alpha);
        left_x = -(width / 2);
        right_x = left_x + width;
        for (index = 0; index < strip_count; index++) {
            if (remaining_height < 34) {
                strip_height = remaining_height;
            } else {
                strip_height = 34;
            }
            pixel_offset = index * (width * 34);
            texture_t = strip_height << 5;
            bottom_y = y - strip_height;
            Gfx_SetVertexAttributes(vertices, (s16)left_x, (s16)y, 0, 0, 0, 255, 255, 255, 255);
            Gfx_SetVertexAttributes(vertices + 1, (s16)left_x, bottom_y, 0, 0, strip_height << 5, 255, 255, 255, 255);
            Gfx_SetVertexAttributes(vertices + 2, (s16)right_x, bottom_y, 0, (s16)(width << 5), texture_t, 255, 255, 255, 255);
            Gfx_SetVertexAttributes(vertices + 3, (s16)right_x, (s16)y, 0, (s16)(width << 5), 0, 255, 255, 255, 255);
            func_800459AC((u8 *)(image + pixel_offset), ((Fragment17TextureHeader *)texture)->format,
                          ((Fragment17TextureHeader *)texture)->size, width, strip_height,
                          1, 0, 2, 2, 0, 0, 0, 0);
            gSPVertex(D_800D0510++, vertices, 4, 0);
            gSP2Triangles(D_800D0510++, 0, 1, 2, 0, 0, 2, 3, 0);
            vertices += 4;
            y -= strip_height;
            remaining_height -= strip_height;
        }
    }
}

extern void GeoRender_ApplyMaterialState();
extern void func_8220A1C4(void *);
extern Fragment17TransitionModelRecord D_822106D8[2];
s32 func_8220A5BC(s32 arg0, s32 arg1) {
    if ((arg0 != 0) && (arg0 == 5) && (D_822106D8[0].unk_16C != NULL)) { // PORT: D_82210844
        func_8220A1C4(D_822106D8[0].unk_16C);
        GeoRender_ApplyMaterialState();
    }
    return 0;
}

void func_8220A608(void *texture) { // PORT: a pointer (was s32)
    s32 intensity;
    Vtx *vertices;
    s32 width;
    s32 remaining_height;
    u8 *image;
    s32 index;
    s32 y;
    s32 strip_height;
    f32 fade;
    f32 intensity_value;
    f32 rounding;
    s32 left_x;
    s32 right_x;
    s16 bottom_y;
    s16 texture_t;

    vertices = (Vtx *)Gfx_AllocDisplayList(3 * 4 * sizeof(Vtx));
    width = ((Fragment17TextureHeader *)texture)->width;
    remaining_height = ((Fragment17TextureHeader *)texture)->height;
    y = remaining_height / 2;
    image = func_8004CA60((u8 *)texture);
    if (vertices != NULL) {
        fade = 1.0f - (f32)(320 - sTransitionRecord.unk_1E) / 360.0f;
        if (fade < 0.001f) {
            fade = 0.0f;
        } else if (fade > 1.0f) {
            fade = 1.0f;
        }
        intensity_value = 255.0f * fade;
        if (intensity_value > 0.0f) {
            rounding = 0.5f;
        } else {
            rounding = -0.5f;
        }
        gSPDisplayList(D_800D0510++, D_8220DEB0);
        intensity = (s32)(rounding + intensity_value);
        gDPSetEnvColor(D_800D0510++, intensity, intensity, intensity, 255);
        left_x = -(width / 2);
        right_x = left_x + width;
        for (index = 0; index < 3; index++) {
            if (remaining_height < 24) {
                strip_height = remaining_height;
            } else {
                strip_height = 24;
            }
            texture_t = strip_height << 5;
            bottom_y = y - strip_height;
            Gfx_SetVertexAttributes(vertices, (s16)left_x, (s16)y, 0, 0, 0, 255, 255, 255, 255);
            Gfx_SetVertexAttributes(vertices + 1, (s16)left_x, bottom_y, 0, 0, strip_height << 5, 255, 255, 255, 255);
            Gfx_SetVertexAttributes(vertices + 2, (s16)right_x, bottom_y, 0, (s16)(width << 5), texture_t, 255, 255, 255, 255);
            Gfx_SetVertexAttributes(vertices + 3, (s16)right_x, (s16)y, 0, (s16)(width << 5), 0, 255, 255, 255, 255);
            func_800459AC((u8 *)(image + index * (width * 48)), ((Fragment17TextureHeader *)texture)->format,
                          ((Fragment17TextureHeader *)texture)->size, width, strip_height,
                          1, 0, 2, 2, 0, 0, 0, 0);
            gSPVertex(D_800D0510++, vertices, 4, 0);
            gSP2Triangles(D_800D0510++, 0, 1, 2, 0, 0, 2, 3, 0);
            vertices += 4;
            y -= strip_height;
            remaining_height -= strip_height;
        }
    }
}

extern void func_8220A608(void *);
s32 func_8220AA08(s32 arg0, s32 arg1) {
    if ((arg0 != 0) && (arg0 == 5) && (D_822106D8[1].unk_16C != NULL)) { // PORT: D_822109B4
        func_8220A608(D_822106D8[1].unk_16C);
        GeoRender_ApplyMaterialState();
    }
    return 0;
}

// PORT: C-owned: two records (the lifted symbol is one record long; the second was D_82210848..D_822109B8)
Fragment17TransitionModelRecord D_822106D8[2];
void func_8220AA54(s32 arg0, s32 arg1) {
    s32 index;
    struct S1_MemoryBlock *pool;
    Fragment17TransitionModelRecord *record;
    Fragment17TransitionModelRecord *entry;
    Fragment17ChoiceEntry *choice;
    s16 *selection;

    selection = (s16 *)&sTransitionRecord;
    for (index = 0; index < 6; index++) {
        choice = &D_8220DEF4[index];
        if (index == 5) {
            choice->enabled = arg1;
        } else {
            choice->enabled = 1;
        }
    }
    *selection = arg0;
    do {
        choice = &D_8220DEF4[*selection];
        if (choice->enabled != 0) {
            break;
        }
        if (*selection > 0) {
            --*selection;
        }
    } while (*selection > 0);
    pool = (struct S1_MemoryBlock *)MainPool_AllocState(main_pool_get_available(), 0);
    for (index = 0; index < 2; index++) {
        entry = &D_822106D8[index];
        entry->layout = process_geo_layout(pool, D_8220DED8[index]);
    }
    MainPool_FinalizeAllocation(pool);
    for (index = 0; index < 2; index++) {
        record = &D_822106D8[index];
        func_8003F018(&record->model);
        func_80037E3C(&record->model, func_8220A154, (void *)index);
        func_8003F114(&record->model, 0, -1, record->layout);
    }
}

/* mkdraft:func_8220AC38 begin */

// Starts the cursor's drop from the top of the screen (state 1) once the menu has faded in, unless func_82208EB0 already
// put the cursor on a painting (state 3: back from a mode, the cursor waits on that mode's painting).
s32 func_8220AC38(void) {
    F17TransitionState *state = &sTransitionRecord.transition;
    s32 ret = 0;
    // PORT: was *(s16 *)(D_82210698 + 0x1A), i.e. 0x822106B2, the state at sTransitionRecord + 2. Since the record is
    // C-owned that word in the lifted block stayed 0, so the drop restarted every time: back from a mode the cursor fell
    // again from the top on the selected painting's column, and the frames of that fall that the menu's partial
    // backdrop redraw (WP rectangles) never repaints stayed on screen as flickering cursor pieces (Event Battle).
    if (state->state == 0) {
        state->state = 1;
        state->unk_02 = 0;
        ret = 1;
    }
    return ret;
}
/* mkdraft:func_8220AC38 end */

// PORT: extern s16 D_822106D4; (now fields of sTransitionRecord, fragment17.h)
s32 func_8220AC64(void) {
    F17TransitionState *state = &sTransitionRecord.transition;
    s32 result = 0;

    if (state->state == 3) { // PORT: was *(s16 *)(D_82210698 + 0x1A), sTransitionRecord's state (see func_8220AC38)
        state->state = 5;
        state->unk_02 = 0;
        *(unk_func_8220AC64_pair *)&sTransitionRecord.unk_24 = *(unk_func_8220AC64_pair *)&sTransitionRecord.unk_1C;
        sTransitionRecord.unk_14 = 0.75f;
        sTransitionRecord.unk_18 = 0.75f;
        (*(s16 *)&sTransitionRecord.unk_0A[0]) = -1;
        func_800226C0(57);
        result = 1;
    }
    return result;
}

void func_8220ACF4(void) {
    (*(s16 *)&sTransitionRecord.unk_0A[0]) = -1;
}

s32 func_8220AD04(void) {
    return (*(s16 *)&sTransitionRecord.unk_0A[0]);
}

s32 func_8220AD10(void) {
    return sTransitionRecord.unk_08;
}

void func_8220AD1C(s16 *arg0) {
    arg0[0] = sTransitionRecord.unk_1C;
    arg0[1] = sTransitionRecord.unk_1E;
}

// PORT: the choice records live in fragment17's loaded image in N64 byte order (fragment17.h), and every reader uses
// Port_ReadBE16 on them: these three copy the cursor point (+0xC/+0xE) and the painting offset (+0x10/+0x12) between
// the records and host-order Vec2s pairs. Native s16 accesses here sent the cursor to byte-swapped coordinates when it
// flew into the selected painting (it vanished off screen, and the rings and twinkles never started).
void func_8220AD38(s32 arg0, void *arg1) {
    Fragment17ChoiceEntry *entry;

    if (arg0 < 6) {
        entry = &D_8220DEF4[arg0];
        Port_WriteBE16((u8 *)entry + 0xC, ((s16 *)arg1)[0]);
        Port_WriteBE16((u8 *)entry + 0xE, ((s16 *)arg1)[1]);
    }
}

void func_8220AD70(s32 arg0, void *arg1) {
    Fragment17ChoiceEntry *entry;

    if (arg0 < 6) {
        entry = &D_8220DEF4[arg0];
        ((s16 *)arg1)[0] = (s16)Port_ReadBE16((u8 *)entry + 0xC);
        ((s16 *)arg1)[1] = (s16)Port_ReadBE16((u8 *)entry + 0xE);
    }
}

void func_8220ADA8(s32 arg0, void *arg1) {
    Fragment17ChoiceEntry *entry;

    if (arg0 < 6) {
        entry = &D_8220DEF4[arg0];
        Port_WriteBE16((u8 *)entry + 0x10, ((s16 *)arg1)[0]);
        Port_WriteBE16((u8 *)entry + 0x12, ((s16 *)arg1)[1]);
    }
}

s32 func_8220ADE0(s32 arg0) {
    s32 result = 0;
    if ((arg0 >= 0) && (arg0 < 6)) {
        // PORT: was *(s32 *)(D_8220DEF8 + arg0 * 0x1C): the lifted D_8220DEF8 is one record long, so entries 1-5
        // read past it. Read the record's word from the loaded image instead (big-endian there).
        result = (s32)Port_ReadBE32((u8 *)&D_8220DEF4[arg0] + 4);
    }
    return result;
}

s32 func_8220AE10(void) {
    return sTransitionRecord.transition.state == 3;
}
