#include "global.h"
#include "controller.h"

#ifdef VERSION_US
extern s32 D_83503BB4;
extern void func_83503048(void);
extern void func_83503188(void);
extern void func_83503324(void);
extern void func_835034A8(void);
extern void func_83503548(void);
void func_835035F0(void) {
    switch (D_83503BB4) {
        case 0:
            func_83503048();
            break;
        case 1:
            func_83503188();
            break;
        case 2:
            func_83503324();
            break;
        case 3:
            func_835034A8();
            break;
        case 4:
            func_83503548();
            break;
    }
}

extern s32 D_83503BA8;
extern void func_800226C0(s32, s32);
s32 func_83503678(s32 arg0) {
    s32 result = arg0;
    if (*(s32 *)((u8 *)&D_83503BA8 + 4) == 2) {
        result = arg0 + 1;
    }
    if (((D_80087200->buttonsPressed & 0x8000) != 0) &&
        (*(s32 *)((u8 *)&D_83503BA8 + 0x14) == 1) &&
        (*(s32 *)((u8 *)&D_83503BA8 + 0x30) == 0xFF)) {
        *(s32 *)((u8 *)&D_83503BA8 + 0x2C) = -1;
        arg0 = result;
        func_800226C0(2, result);
        result = arg0;
        if (*(s32 *)((u8 *)&D_83503BA8 + 4) >= 2) {
            *(s32 *)((u8 *)&D_83503BA8 + 4) = 2;
            return 0x1770;
        }
    }
    return result;
}

/* Keep jtbl_83503E64's first three words in the late-rodata block so the
 * compiler-generated jtbl_83503E50 precedes them at the retail boundary. */
// PORT: func_83503720 (hand-maintained assembly in the decomp) is in C at the end of this file
s32 func_83503720(s32);

extern void func_83502EF0();
s32 func_83503720(s32);
extern void func_800086A4(s32);
extern void StageFade_StartFromOpaque(s32);
void func_80064D28(void);
void func_835038BC(void) {
    s32 temp_v0;
    s32 var_s0;

    var_s0 = 0;
    func_800086A4(2);
    StageFade_StartFromOpaque(0x1E);
    do {
        func_80064D28();
        func_83502EF0();
        temp_v0 = func_83503720(var_s0);
        var_s0 = temp_v0;
    } while (temp_v0 != 5);
}

/* mkdraft:func_83503918 begin */
extern u8 D_1000000[];
extern u8 D_446E30[];
extern u8 D_447D00[];
extern u8 D_83503F58[];
extern s16 D_83503E84;
extern s32 D_83503F50;
extern s32 D_835040D8;

typedef struct {
    s16 unk_00;
    s16 unk_02;
    s16 unk_04;
    s16 unk_06;
} unk_D_83503E80;

extern unk_D_83503E80 D_83503E80;

// PORT: main_pool_push_state is declared in main_pool.h
// PORT: main_pool_pop_state is declared in main_pool.h
extern void Gfx_InitDisplayListBuffers(s32, s32);
extern void Gfx_FreeDisplayListBuffers(void);
// PORT: StageContext_Allocate is declared in port_types.h
// PORT: func_8004C09C is declared in port_types.h
// PORT: func_8004D690 is declared in port_types.h
extern void func_8004C4B0(s32);
extern void func_8004C8C0(s32);
// PORT: func_8004C990 is declared in port_types.h
extern s32 func_87F08E3C(s32, s32);
extern void func_80047588(s32, s32);
extern void Asset_LoadToSegment(u32, u8 *, u8 *, s32);
extern void func_8350026C(void);
extern void func_87F0DBE0(u8 *, s32);
// PORT: func_80008514 is declared in port_types.h
extern void func_835038BC(void);
extern void func_800086A4(s32);
extern void func_80008574(void);
extern void func_80047610(void);
extern void func_8004C398(void);



s32 func_83503918(s32 arg0, void *arg1) {
    void *sp24; // PORT: a pointer (was 32-bit)

    D_83503E80 = *(unk_D_83503E80 *)arg1;
    main_pool_push_state(0x474C4344);
    Gfx_InitDisplayListBuffers(0x20000, 0);
    sp24 = StageContext_Allocate(1, 1, 2, 0, 2, 1);
    func_8004C09C(7);
    if (D_83503E84 == 0) {
        D_83503F50 = func_8004D690(0x1A);
    } else {
        D_83503F50 = func_8004D690(0xD);
    }
    func_8004C4B0(0x49);
    func_8004C8C0(0x136);
    func_8004C8C0(0x102);
    func_8004C8C0(0x101);
    func_8004C8C0(0x44);
    func_8004C8C0(0x35);
    D_835040D8 = func_87F08E3C(func_8004C990(0x136, 0), 0x0F000000);
    func_80047588(0x10, 0);
    Asset_LoadToSegment(((u32)D_1000000 & 0x0F000000) >> 24, D_446E30, D_447D00, 0);
    func_8350026C();
    func_87F0DBE0(D_83503F58, sp24);
    func_80008514(sp24);
    func_835038BC();
    func_800086A4(2);
    func_80008574();
    func_80047610();
    func_8004C398();
    Gfx_FreeDisplayListBuffers();
    main_pool_pop_state(0x474C4344);
    return 0;
}
/* mkdraft:func_83503918 end */

// PORT: C for the decomp's hand-maintained func_83503720 (hand_asm/fragments/1/func_83503720_manual.s), translated
// from its instructions: the state machine of this fragment's loop (func_835038BC). The jump table jtbl_83503E64 holds
// cases 0..4 at 0x83503758, 0x835037D4, 0x8350383C, 0x8350384C and 0x83503880.
extern s32 D_83503DAC;
extern s32 D_83503AC0;
extern u8 D_83503F30[];
extern u8 StageContext_GetFadeMode(void);
extern void func_80021ED8(s32);
extern void func_800225C4(s32);
extern void StageContext_SetClearColor(u16);
extern s32 StageFade_StartFromTransparent(s32);
extern void func_87F034CC(void *);
extern void func_87F0DC4C(void *);
s32 func_83503720(s32 arg0) {
    s32 *state = &D_83503BA8;

    state[0] = arg0;
    switch ((u32)arg0) {
        case 0:
            D_83503DAC = 0;
            if (StageContext_GetFadeMode() != 0) {
                break;
            }
            state[0] = 2;
            if (((s16 *)&D_83503E80)[2] == 0 && ((s16 *)&D_83503E80)[0] == 1) {
                func_80021ED8(0x58);
            } else {
                func_80021ED8(0x5F);
            }
            if (D_83503AC0 == 0) {
                func_800226C0(0xA5, 0);
                D_83503AC0 = 1;
            }
            break;
        case 1:
            D_83503F50 = 0;
            if (state[5] == 1) {
                D_83503DAC = func_83503678(D_83503DAC);
            }
            if (D_83503DAC >= 0x177A) {
                func_800225C4(2);
                state[0] = 3;
                StageContext_SetClearColor(1);
                StageFade_StartFromTransparent(0xF);
            }
            break;
        case 2:
            func_835035F0();
            break;
        case 3:
            if (StageContext_GetFadeMode() == 1) {
                state[2] = 2;
                func_87F034CC(D_83503F30);
                state[0] = 4;
                state[4] = 0;
            }
            break;
        case 4:
            state[4]++;
            if (state[4] >= 6) {
                state[0] = 5;
            }
            break;
    }
    func_87F0DC4C(D_83503F58);
    return state[0];
}
#endif
