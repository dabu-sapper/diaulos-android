#include "global.h"

// Prototypes of functions defined in other files (from their definitions; tools/add_prototypes.py)
s32 func_80048E30(u8*, s32, s32, const char*, s32);
void func_80049064(s32, s32, s32, const char*);
void func_800495F8(s32, s32, s32, const char*, ...);
s32 func_80049668(s32);
void func_800496A4(s32, s32);
// PORT: func_8004C874 is declared in port_types.h



#ifdef VERSION_US
extern void ModelPreview_TryCopySelection();
extern void func_88600020();
extern void func_88600074();
extern void func_88004FF0();
extern u16 D_88308934;
extern u8 D_88308E06[];
extern u8 D_88308E09[];
extern s8 D_88308E04;
void func_88300020(s32 arg0, s32 arg1) { ModelPreview_TryCopySelection(arg0); func_88600020(arg1); func_88600074(arg0); }

extern u8 *D_8860189C;
extern s32 D_88601898;
extern u8 *D_88308DE8;
extern u16 D_88308DF8[];
extern u16 D_88308DFA;
extern u8 D_88308DFD;
extern u8 D_88308DFE;
extern u8 D_88308E0B;
extern u8 D_88308E0C;
extern u8 D_88308E0E;
extern u8 D_88308E11;
extern void func_88001D0C(void *);
extern void func_88307FB0(void *);
extern void *func_8004B7A4(s32);
extern s32 func_80042FBC(void *, s32);
extern void func_88600C38(u16, s32);
extern u8 func_883083C8(u8 *);
extern u8 func_88308464(const u8 *);
void func_88300054(s16 arg0, u8 arg1, u8 arg2) {
    s32 previous;
    s32 next;

    if (arg1 != 0) {
        previous = 1;
    } else {
        previous = 0;
    }
    if (arg2 != 0) {
        next = 1;
    } else {
        next = 0;
    }
    if (arg0 == 0x800) {
        *(s16 *)(D_8860189C + 10) -= arg1;
    } else if (arg0 == 0x400) {
        *(s16 *)(D_8860189C + 10) += arg2;
    }
    func_88001D0C(D_8860189C);
    func_88307FB0(D_8860189C);
    D_88308DF8[0] = *((u16 **)(u32)D_88601898)[*(s16 *)(D_8860189C + 8)];
    func_8004B7A4(D_88308DF8[0]);
    func_80042FBC(D_88308DE8, D_88308DF8[0]);
    func_8004B7A4(D_88308DF8[0]);
    D_88308DFA = D_88308DF8[0];
    func_8004B7A4(D_88308DF8[0]);
    func_88600C38(D_88308DFA, 0);
    func_8004B7A4(D_88308DF8[0]);
    D_88308E11 = 3;
    D_88308E0B = 2;
    D_88308E0C = 2;
    D_88308E09[0] = 2;
    D_88308DFD = func_883083C8(D_8860189C);
    D_88308DFE = func_88308464(D_8860189C);
    if ((D_88308DFD ? 1 : 0) != previous || (D_88308DFE ? 1 : 0) != next) {
        D_88308E0E = 2;
    }
}

extern void *D_88308DF0;
extern u16 D_88308DFA;
extern s32 func_886000F0(u16);
extern s32 func_80042FBC(void *, s32);

extern u16 D_88308DF8[];
void func_88300230(u16 species) {
    if (func_886000F0(species) != 0) {
        if (species != D_88308DF8[0]) {
            if (func_80042FBC(D_88308DF0, species) != 0) {
                D_88308DF8[0] = species;
            }
        }
    } else {
        D_88308DFA = D_88308DF8[0] = species;
    }
}

s32 func_8004C4B0(s32 value);
extern void func_8004C8C0();
void func_883002B8(void) {
    func_8004C4B0(1);
    func_8004C4B0(2);
    func_8004C4B0(3);
    func_8004C4B0((s32) D_88308934);
    func_8004C8C0(0x14C);
    func_88004FF0(0x3B);
}

void func_88300304(void) { func_8004C8C0(155); func_8004C8C0(265); }

extern s8 D_88006868;
extern s8 D_88308DFF;
extern u8 D_88308E00;
extern u8 D_88308E18[];
extern s32 D_88601890;
extern s32 D_88308930;
extern s16 D_88308E02;
extern s8 D_88308E05;
extern s32 func_8000204C(void);
extern s32 func_8005DE1C(s32 index);
extern s32 func_8800005C(void);
extern void func_880002F4(u8 *arg0, s16 arg1);
extern void func_880022F0(void);
extern void func_88306E90(s16 arg0, s16 arg1, s16 arg2, s16 arg3, u8 arg4, s8 arg5);
// PORT: main_pool_pop_state is declared in main_pool.h
// PORT: main_pool_push_state is declared in main_pool.h

// Screen-mode switcher for fragment 32, storing arg0 in D_88308930. Mode 0
// (or leaving mode 0) clears D_88308E05. Mode 1 (or coming from mode 0)
// waits for a retrace, then pops and pushes the 'part' main-pool state and
// rebuilds the screen through func_883002B8 (entering) or func_88300304
// (already in mode 1). Mode 2 resets the window at D_88308E18 through
// func_880002F4 and calls func_88306E90 with colors 0x5D/0x91/0xC3/0xF6,
// a kind of 4 or 3 (4 when the word at D_88601890 + 0x244 is zero,
// func_8800005C returns 0 and func_8005DE1C accepts D_88006868) and the
// byte at D_88601890 + 0. Mode 3 resets the same window with colors
// 0x69/0xA0/0xC9/0xF2 kind 4, runs func_880022F0 and zeroes the fade
// words D_88308DFF/D_88308E00/D_88308E02/D_88308E04.
void func_8830032C(s32 arg0) {
    s32 sp23;
    u8 var_v0;

    if ((arg0 == 0) || (D_88308930 == 0)) {
        D_88308E05 = 0;
    }
    if ((arg0 == 1) || (D_88308930 == 1)) {
        if (func_8000204C() == 0) {
            do {

            } while (func_8000204C() == 0);
        }
        main_pool_pop_state(0x70617274);
        main_pool_push_state(0x70617274);
        if (arg0 == 1) {
            func_883002B8();
        } else {
            func_88300304();
        }
    }
    switch (arg0) {                                 /* irregular */
    case 2:
        if ((*(s32 *)((u8 *)D_88601890 + 0x244) == 0) && (func_8800005C() == 0) && (func_8005DE1C((s32)D_88006868) != 0)) {
            var_v0 = 4;
        } else {
            var_v0 = 3;
        }
        sp23 = var_v0;
        func_880002F4(&D_88308E18, 0);
        func_88306E90(0x5D, 0x91, 0xC3, 0xF6, (u8)(s32)var_v0, (s8)(*(s32 *)((u8 *)D_88601890 + 0)));
        break;
    case 3:
        func_880002F4(&D_88308E18, 0);
        func_88306E90(0x69, 0xA0, 0xC9, 0xF2, 4U, 0);
        func_880022F0();
        D_88308DFF = 0;
        D_88308E04 = 0;
        D_88308E00 = 0;
        D_88308E02 = 0;
        break;
    }
    D_88308930 = arg0;
}

extern void func_88306404(s32);
void func_883004E4(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    if (arg0 != 0) {
        func_88306404(0);
    }
    if (arg1 != 0) {
        func_88306404(1);
    }
    if (arg2 != 0) {
        func_88306404(2);
    }
    if (arg3 != 0) {
        func_88306404(3);
    }
}

s32 func_88300550(void) {
    s32 index;

    index = 0;
    do {
        if (D_88308E06[index] != 0) {
            return 1;
        }
        index++;
    } while (D_88308E09 != &D_88308E06[index]);
    return 0;
}

void func_8830058C(u8 value) {
    s32 index;

    index = 0;
    do {
        D_88308E06[index] = value;
        index++;
    } while (D_88308E09 != &D_88308E06[index]);
}

// PORT: func_8004C990 is declared in port_types.h
extern void func_8004D1FC(s32);
extern void GfxRect_DrawTextured(s16, s16, s16, s16, s16, s16, s16, s16, s32);
void func_883005B8(s32 arg0) {
    func_8004D1FC(func_8004C990(0x108, arg0 + 1));
    GfxRect_DrawTextured((s32) (s16) ((arg0 * 0x3C) + 0x43), 0xD5, 0x3C, 0x3E, -0x10, -0x10, 0x400, 0x400, 0);
}

extern s32 D_8800687C;
extern s32 D_88601890;
extern u16 D_8800686A;
extern u8 D_8800686D[];
extern u8 D_88308894[];
extern u8 D_8830889C[];
extern u8 D_883088A0[];
extern u8 D_883088A4[];
extern u8 D_883088A8[];
extern u8 D_883088AC[];

void func_88300640(void) {
    s32 i;

    func_800496A4(8, 1);
    func_80049064(157, 74, 1, D_8800686D);
    func_800496A4(4, 2);
    func_80048E30(D_8800687C, 115, 100, func_8004C874(13, 9), 1);
    func_80049668(0);
    func_800495F8(151, 100, 0, D_88308894, D_8800686A);
    // FAKE: the empty statements select $v0 for D_88601890; diff score 25 without them.
    if (1) {} if (1) {} if (1) {} if (1) {}
    if (*(s32 *)D_88601890 >= 4) {
        func_800495F8(236, 152, 2, D_8830889C, ((u8 *)D_88601890)[0x38E]);
        func_800495F8(236, 172, 2, D_883088A0, ((u8 *)D_88601890)[0x38F]);
        func_80049668(1);
        for (i = 0; i != 2; i++) {
            func_80048E30(D_8800687C, 77, 152 + i * 20, func_8004C874(40, i + 4), 1);
        }
        func_800496A4(8, 1);
        func_80049064(157, 124, 1, func_8004C874(40, 20));
    } else {
        func_800495F8(236, 132, 2, D_883088A4, ((u8 *)D_88601890)[0x38B]);
        func_800495F8(236, 152, 2, D_883088A8, ((u8 *)D_88601890)[0x38C]);
        func_800495F8(236, 172, 2, D_883088AC, ((u8 *)D_88601890)[0x38D]);
        func_80049668(1);
        for (i = 0; i != 3; i++) {
            func_80048E30(D_8800687C, 77, 132 + i * 20, func_8004C874(40, i + 3), 1);
        }
    }
}

extern Gfx *D_800D0510;
// PORT: func_8004C990 is declared in port_types.h
// PORT: func_8004D19C is declared in port_types.h
extern s8 D_88308DFF;
extern u8 D_88308E00;
void func_8830088C(void) {
    gDPPipeSync(D_800D0510++);
    gDPSetCombine(D_800D0510++, 0x309661, 0x552EFF7F);
    gDPSetPrimColor(D_800D0510++, 0, 0, 0xA0, 0xA0, 0x96, 0xFF);
    gDPSetEnvColor(D_800D0510++, 0x0A, 0x0A, 0x0A, 0xFF);
    func_8004D19C(0x1FA, 0x16E, func_8004C990(0x9B, D_88308DFF), 0, 0);
    if (D_88308E00 > 0) {
        D_88308DFF += 2;
    } else {
        D_88308DFF += 1;
    }
    if (D_88308DFF >= 0xF) {
        D_88308DFF -= 0xF;
    }
}

extern u8 *func_8004CA60(u8 *);
extern void func_800459AC(u8 *, u8, u8, u16, s32, s32, s32, s32, s32, s32, s32, s32, s32);
// PORT: func_8004C990 is declared in port_types.h
// PORT: func_8004D19C is declared in port_types.h
extern s32 func_8830602C(void);
extern void func_8830639C(void);
extern void func_8830610C(s16, s16, u16, u16);
extern u8 *D_88308938;
extern u8 D_88308E0F;
extern s16 D_88308F10;
void func_8830099C(void) {
    func_800459AC(
        func_8004CA60(D_88308938),
        D_88308938[4],
        D_88308938[5],
        *(u16 *)D_88308938,
        *(u16 *)(D_88308938 + 2),
        1, 0, 1, 1, 3, 3, 0, 0
    );
    if (func_8830602C() != 0) {
        func_8830639C();
    }
    if (D_88308E0F != 0) {
        func_8830610C(0x11E, 0x3A, 0x13, 0xDE);
        func_8004D19C(0x123, D_88308F10, func_8004C990(0x10B, 0), 0, 0);
    }
}

s32 func_88300A78(void) { s32 value = D_88308E04; s32 result; if (value < 5) { result = value & 0xFF; } else { result = (8 - value) & 0xFF; } D_88308E04 = value + 1; if (D_88308E04 >= 8) { D_88308E04 = 0; } return result; }

extern u8 D_88308E0A;
extern u8 D_88308E0B;
extern u8 D_88308E0C;
extern u8 D_88308E0D;
extern u8 D_88308E0E;
extern u8 D_88308E10;
void func_88300AC4(u16 arg0) {
    if (arg0 != 0) {
        func_8830058C(0);
        D_88308E0D = 3;
    } else {
        func_8830058C(3);
        D_88308E0D = 0;
    }
    D_88308E0A = 3;
    D_88308E0B = 3;
    D_88308E0C = 3;
    D_88308E0E = 3;
    D_88308E0F = 3;
    D_88308E10 = 3;
    D_88308E09[0] = 3;
}

extern s32 func_80026098();
extern void func_80026068();
extern s32 func_8830609C();
extern s32 func_88004EC0();
extern s32 func_88004EB0();
extern void func_883067C4();
extern void func_8830032C();
extern void func_883004E4();
extern void func_883064C8(s32);
extern void func_88306F18();
extern void func_88306F90();
extern void func_8830700C();
extern void func_88307DA4();
extern s32 func_88307F28();
extern void func_88305CA8();
extern s32 func_80043064(void *);
extern s32 func_80001FF0();
extern void func_800226C0();
extern void func_880020CC();
extern u8 D_88308E12;
extern u8 D_88308E13;
extern u8 D_88308E0A;
extern u8 D_88308E0D;
extern u8 D_88308E0F;
extern s8 D_88308DFC;
extern s32 D_88308E50;
extern s32 D_88308EA0;
extern s8 D_88308EB1;
extern u8 D_88601896;
extern s32 D_88006860;
extern s32 D_80087200;

#define SEL ((u8 *)D_8860189C)
#define SELS(o) (*(s16 *)(SEL + (o)))
#define SELW(o) (*(s32 *)(SEL + (o)))
#define ENT0 (*((u16 **)(u32)D_88601898)[SELS(8)])
#define MST ((u8 *)D_88601890)
#define MSTW(o) (*(s32 *)(MST + (o)))
#define PAD(o) (*(u16 *)(*(u8 **)&D_80087200 + (o)))
#define BTN PAD(8)
#define SEL_EMPTY ((SELS(0) == 0 && SELW(4) == 0 && SELS(0x22) == 0) ? 1 : 0)
#define CONF (D_88308DF8[0] == ENT0 && (*(u16 *)((u8 *)D_88308DF0 + 0x28) & 2) == 0 && SEL_EMPTY != 0 && D_88308E09[0] == 0 && D_88308E0F == 0)

void func_88300B48(void) {
    s32 r;
    s32 saved;
    u8 x;
    s32 i;
    s32 btn;
    s32 n_c3a;
    s32 n_c3b;
    s32 n_c2v;

    saved = SELS(8);
    r = func_80026098();
    x = r;
    if (D_88308E13 != 0 && r == 0) {
        D_88308E12 = 3;
    }
    D_88308E13 = r;
    i = 0;
    do {
        if (D_88308E06[i] != 0) {
            D_88308E06[i]--;
        }
        i++;
    } while (i != 3);
    if (D_88308E09[0] != 0) {
        D_88308E09[0]--;
    }
    if (D_88308E0B != 0) {
        D_88308E0B--;
    }
    if (D_88308E0C != 0 && D_88308930 != 2) {
        D_88308E0C--;
    }
    if (D_88308E0D != 0) {
        D_88308E0D--;
    }
    if (D_88308E0E != 0 && D_88308930 != 0) {
        D_88308E0E--;
    }
    if (D_88308E0F != 0) {
        D_88308E0F--;
    }
    if (D_88308E10 != 0 && D_88308E50 == 1) {
        D_88308E10--;
    }
    if (D_88308E0A != 0) {
        D_88308E0A--;
        goto end;
    }
    if (D_88308E11 != 0) {
        D_88308E11--;
        if (D_88308E11 != 0) {
            goto end;
        }
        func_8004B7A4(D_88308DF8[0]);
        func_80026068(D_88308DF8[0] >= 0xFE ? 0xC9 : D_88308DF8[0]);
        func_8004B7A4(D_88308DF8[0]);
        goto end;
    }
    if (D_88308E12 != 0) {
        D_88308E12--;
        goto end;
    }
    if (func_8830609C() == 0) {
        goto end;
    }
    switch (D_88308930) {
    case 0:

        if ((BTN & 0x4000) && CONF) {
            if (MSTW(0) >= 4) {
                func_800226C0(0x48);
                MSTW(0) = MSTW(4);
                func_883067C4(0);
                func_8830032C(2);
                func_883004E4(1, 1, 1, 1);
                D_88308E10 = 2;
            } else if (MSTW(0x244) != 0) {
                func_800226C0(0x48);
                func_8830032C(3);
                func_883004E4(0, 1, 1, 0);
            } else {
                func_800226C0(0x56);
                D_88006860 = 7;
            }
            goto end;
        }
        if ((BTN & 0x10) && CONF) {
            if (MSTW(0) >= 4) {
                if (MST[0x38E] != 0x1A) {
                    goto end;
                }
                func_800226C0(0x44);
                func_883064C8(MSTW(0) == 4 ? 5 : 4);
                D_88308E10 = 2;
            } else {
                func_800226C0(0x47);
                func_8830032C(2);
                func_883004E4(0, 1, 1, 0);
            }
            goto end;
        }
        if ((BTN & 0x20) && CONF) {
            if (MSTW(0) >= 3) {
                goto end;
            }
            func_800226C0(0x47);
            func_8830032C(3);
            func_883004E4(0, 1, 1, 0);
            goto end;
        }
        if ((BTN & 0x8000) && CONF) {
            if (func_886000F0(D_88308DF8[0]) == 0) {
                func_800226C0(0x49);
                goto end;
            }
            func_800226C0(0x47);
            func_80043064(D_88308DF0);
            func_88300020(D_88308DE8, D_88308DF0);
            func_8830032C(1);
            func_883004E4(MSTW(0) >= 4 ? 0 : 1, 1, 1, 1);
            D_88308DFC = 1;
            func_88004EB0();
            D_88308DFD = func_883083C8(D_8860189C);
            D_88308DFE = func_88308464(D_8860189C);
            goto end;
        }
        func_880020CC(D_8860189C);
        func_88307FB0(D_8860189C);
        func_88300230(ENT0);
        goto end;
    case 1:
        if (x != 0) {
            goto end;
        }
        if (D_88308E09[0] != 0) {
            goto end;
        }
        btn = BTN;
        if (btn & 0x4000) {
            func_800226C0(0x48);
            func_88300020(D_88308DF0, D_88308DE8);
            func_8830032C(0);
            func_883004E4(MSTW(0) >= 4 ? 0 : 1, 1, 1, 1);
        } else if (btn & 0x8000) {
            switch (D_88308DFC) {
            case 0:
                func_800226C0(0x47);
                D_88006860 = 3;
                break;
            case 1:
                func_800226C0(0x47);
                D_88006860 = 2;
                break;
            case 2:
                func_80026068(D_88308DF8[0] >= 0xFE ? 0xC9 : D_88308DF8[0]);
                break;
            }
        } else {
            r = func_88004EC0();
            if (r == 0x200) {
                if (D_88308DFC != 0) {
                    D_88308E06[D_88308DFC] = 2;
                    D_88308DFC--;
                    D_88308E06[D_88308DFC] = 2;
                    func_800226C0(0x46);
                }
            } else if (r == 0x100) {
                if (D_88308DFC != 2) {
                    D_88308E06[D_88308DFC] = 2;
                    D_88308DFC++;
                    D_88308E06[D_88308DFC] = 2;
                    func_800226C0(0x46);
                }
            } else {
                btn = PAD(6);
                if ((btn & 0x300) == 0 && (btn & 0xC00) != 0) {
                    D_88308DFD = func_883083C8(D_8860189C);
                    D_88308DFE = func_88308464(D_8860189C);
                    btn = PAD(6);
                    if (btn & 0x800) {
                        if (D_88308DFD != 0) {
                            func_88300054(0x800, D_88308DFD, D_88308DFE);
                        }
                    } else if (btn & 0x400) {
                        if (D_88308DFE != 0) {
                            func_88300054(0x400, D_88308DFD, D_88308DFE);
                        }
                    }
                }
            }
        }
        goto end;
    case 2:
        n_c2v = D_88308E09[0];
        if (n_c2v == 0 && D_88308E0F == 0 && (BTN & 0x4000)) {
            func_800226C0(0x48);
            func_8830032C(0);
            func_883004E4(0, 1, 1, 0);
            goto end;
        }
        if (D_88308EA0 == 0 && n_c2v == 0) {
            btn = BTN;
            if (btn & 0x8000) {
                func_800226C0(0x47);
                if (MSTW(0) != (&D_88308EB1)[0]) {
                    D_88308E10 = 2;
                }
                if (D_88308EB1 == 3) {
                    MSTW(4) = MSTW(0);
                    MSTW(0) = 4;
                    func_883067C4(1);
                    func_883004E4(1, 1, 1, 1);
                } else {
                    func_883064C8(D_88308EB1);
                    func_88300230(ENT0);
                    func_883004E4(0, 1, 1, 0);
                }
                func_8830032C(0);
            } else if (btn & 0x800) {
                func_88306F18(func_8800005C() != 0 ? 1 : 0);
            } else if (btn & 0x400) {
                func_88306F90();
            }
        }
        func_8830700C();
        goto end;
    case 3:
        n_c3a = D_88308E02;
        if ((n_c3a ^ 0) == -1) {
            if ((BTN & 0xCF00) == 0) {
                goto end;
            }
            D_88308E02 = -(u16)((f32)func_80001FF0() * 0.5f / 2);
            func_800226C0(0x50);
            D_88308E0C = 2;
            goto end;
        }
        if (n_c3a > 0) {
            D_88308E02 = n_c3a - 1;
            if (D_88308E02 != 0) {
                goto end;
            }
            D_88308E02 = -1;
            goto end;
        }
        if (D_88308E00 > 0) {
            D_88308E00--;
            if (D_88308E00 != 0) {
                goto end;
            }
            func_883067C4(1);
            if (D_88601896 > 0) {
                func_800226C0(0x50);
                func_8830032C(0);
                func_883004E4(0, 1, 1, 0);
                goto end;
            }
            func_800226C0(0x4F);
            D_88308E0C = 2;
            D_88308E02 = (u16)((f32)func_80001FF0() * 0.8f / 2);
            goto end;
        }
        if (n_c3a < 0) {
            D_88308E02 = n_c3a + 1;
            if (D_88308E02 == -1) {
                D_88308E02 = 0;
            }
        }
        if (D_88308E09[0] == 0 && D_88308E0F == 0 && func_88307F28() != 0) {
            n_c3b = D_88308E02;
            if (n_c3b == 0 && (BTN & 0x4000)) {
                func_800226C0(0x48);
                func_883067C4(0);
                func_8830032C(0);
                func_883004E4(0, 1, 1, 0);
            } else if (D_88308EA0 == 0) {
                btn = BTN;
                if (n_c3b == 0 && (btn & 0x8000)) {
                    switch (D_88308EB1) {
                    case 2:
                        func_800226C0(0x4C);
                        D_88308E0C = 2;
                        D_88308E00 = (u16)((f32)func_80001FF0() * 1.1f / 2);
                        btn = BTN;
                        break;
                    case 3:
                        func_800226C0(0x48);
                        func_883067C4(0);
                        func_8830032C(0);
                        func_883004E4(0, 1, 1, 0);
                        btn = BTN;
                        break;
                    }
                }
                if (btn & 0x800) {
                    func_88306F18(0);
                } else if (btn & 0x400) {
                    func_88306F90();
                }
            }
        }
        if (D_88308930 == 3) {
            func_8830700C();
            if (D_88308EA0 == 0) {
                func_88307DA4();
            }
        }
        goto end;
    }
end:
    func_88305CA8();
    if (saved != SELS(8)) {
        D_88308E05 = 0;
    }
}

#undef CONF
#undef SEL_EMPTY
#undef BTN
#undef PAD
#undef MSTW
#undef MST
#undef ENT0
#undef SELW
#undef SELS
#undef SEL


// PORT: C draft for the decomp's assembly (not a byte match; functionally checked against the retail
// instructions by the decomp team, Nov 27 2026, best_unmatched_drafts.c). `// FAKE` lines are dead code.
extern void GfxRect_DrawTextured(s16, s16, s16, s16, s16, s16, s16, s16, s32);
/* r2_00 draft of func_88301C00 */
#define GW(a, b) { Gfx *_g = (Gfx *)(D_800D0510++); _g->words.w0 = (a); _g->words.w1 = (b); }
#define COLP00(p) (((p)[0] << 24) | ((p)[1] << 16) | ((p)[2] << 8) | 0xFF)
#define COLP01(p) (((p)[0] << 24) | ((p)[1] << 16) | 0xFF | ((p)[2] << 8))
#define COLP02(p) (((p)[0] << 24) | ((p)[2] << 8) | ((p)[1] << 16) | 0xFF)
#define COLP03(p) (((p)[0] << 24) | ((p)[2] << 8) | 0xFF | ((p)[1] << 16))
#define COLP04(p) (((p)[0] << 24) | 0xFF | ((p)[1] << 16) | ((p)[2] << 8))
#define COLP05(p) (((p)[0] << 24) | 0xFF | ((p)[2] << 8) | ((p)[1] << 16))
#define COLP06(p) (((p)[1] << 16) | ((p)[0] << 24) | ((p)[2] << 8) | 0xFF)
#define COLP07(p) (((p)[1] << 16) | ((p)[0] << 24) | 0xFF | ((p)[2] << 8))
#define COLP08(p) (((p)[1] << 16) | ((p)[2] << 8) | ((p)[0] << 24) | 0xFF)
#define COLP09(p) (((p)[1] << 16) | ((p)[2] << 8) | 0xFF | ((p)[0] << 24))
#define COLP10(p) (((p)[1] << 16) | 0xFF | ((p)[0] << 24) | ((p)[2] << 8))
#define COLP11(p) (((p)[1] << 16) | 0xFF | ((p)[2] << 8) | ((p)[0] << 24))
#define COLP12(p) (((p)[2] << 8) | ((p)[0] << 24) | ((p)[1] << 16) | 0xFF)
#define COLP13(p) (((p)[2] << 8) | ((p)[0] << 24) | 0xFF | ((p)[1] << 16))
#define COLP14(p) (((p)[2] << 8) | ((p)[1] << 16) | ((p)[0] << 24) | 0xFF)
#define COLP15(p) (((p)[2] << 8) | ((p)[1] << 16) | 0xFF | ((p)[0] << 24))
#define COLP16(p) (((p)[2] << 8) | 0xFF | ((p)[0] << 24) | ((p)[1] << 16))
#define COLPS(p) (((u32)(((p)[0]) & 0xFF) << 24) | ((u32)(((p)[1]) & 0xFF) << 16) | ((u32)(((p)[2]) & 0xFF) << 8) | 0xFF)
#define COLP17(p) (((p)[2] << 8) | 0xFF | ((p)[1] << 16) | ((p)[0] << 24))
#define COLP18(p) (0xFF | ((p)[0] << 24) | ((p)[1] << 16) | ((p)[2] << 8))
#define COLP19(p) (0xFF | ((p)[0] << 24) | ((p)[2] << 8) | ((p)[1] << 16))
#define COLP20(p) (0xFF | ((p)[1] << 16) | ((p)[0] << 24) | ((p)[2] << 8))
#define COLP21(p) (0xFF | ((p)[1] << 16) | ((p)[2] << 8) | ((p)[0] << 24))
#define COLP22(p) (0xFF | ((p)[2] << 8) | ((p)[0] << 24) | ((p)[1] << 16))
#define COLP23(p) (0xFF | ((p)[2] << 8) | ((p)[1] << 16) | ((p)[0] << 24))
#define COL(p) (((p)[0] << 24) | ((p)[1] << 16) | ((p)[2] << 8) | 0xFF)
#define COLB(p) (0xFF | ((p)[0] << 24) | ((p)[1] << 16) | ((p)[2] << 8))
#define CMIXV(f, p, i) ((s32)(((f = ((p)[(i) + 0xC] * a0 + (p)[i] * a1) / 255.0f), f + (0.0f < f ? 0.5f : -0.5f))) & 0xFF)
#define CMIXN(f, p, i) ((s32)(((f = ((p)[(i) + 0xC] * a0 + (p)[i] * a1) / 255.0f), f + (0.0f < f ? 0.5f : -0.5f))))
#define CMIX(p, i) ((s32)(((f = ((p)[(i) + 0xC] * a0 + (p)[i] * a1) / 255.0f), f + (0.0f < f ? 0.5f : -0.5f))) & 0xFF)

extern Gfx D_80094DE0[];
extern Gfx D_80094E38[];
extern Gfx D_80094F50[];
extern Gfx D_80094EC0[];
extern Gfx D_80094E00[];
extern s32 D_88308DEC;
extern s32 D_88308DF4;
extern s32 D_886017AC;
extern s8 D_88308DFC;
extern u8 D_88308E38[];
extern s32 D_880068AC;
extern s32 D_8800687C;
extern s8 D_88601895;
extern u8 D_88601896;
extern u8 D_88308740[];
extern s32 D_88308E50;
extern u8 D_88308EB0;
extern s8 D_88308EB1;
extern u8 D_88308750[];
extern u8 D_88308768[];
extern u8 D_88308780[];
extern u8 D_8830878C[];
extern u8 D_883087A4[];
extern s32 D_8830893C;
extern s32 D_88308940;
extern s32 D_88308948[];
extern s32 D_88308964;
extern s32 D_88308960;
extern s32 D_88308968;
extern s32 D_8800ECD0;
extern s32 D_8800ECCC;
extern s32 D_8800ECFC;
extern s32 D_8800ED04;
extern char D_883088DC[];
extern char D_883088E4[];
extern char D_883088F0[];
extern char D_883088F8[];
extern s32 func_8830609C(void);
extern void func_800088DC();
extern s32 func_80043064(void *);
extern s32 func_80043678(void *);
extern void func_886013BC(s32, s32);
extern void func_88005390();
extern void func_800468A0(s32);
extern s32 func_8800005C(void);
extern void func_88000C2C(u16, s16, s16, s16, s16, u16, s16, s16, s16, s16);
extern void func_88307938();
extern void func_8004D1FC();
extern s32 func_8004D27C(void *, s32, s32);
extern void func_80006F70();
extern void func_88002BA0(u8, u8, u8);
extern void func_88308530(s32, s32, s32);
extern u8 func_886000C8(u16);
extern void func_800498C4(void);
extern void func_88000EC0(void *, s16, s32);
extern void func_80049628(s32, s32, s32);
extern void func_8004989C(s32);
extern s32 func_8004C594(s32, s32);
extern void * func_8004C8A0(void *, s32, s32, s32);
extern s32 func_88307AD0(s32, s8);
extern s32 func_88307BCC(s32, u8);
extern void func_88300640(void);
extern void func_800499EC(void);
extern void func_8830865C();
extern s32 func_88300550(void);
extern void func_883005B8(s32);
extern u8 func_8006397C(u8);
extern u8 func_800639C0(u8);
extern void func_88600170(s32, s32, s8);
extern void func_88307468(void);
extern void func_883074E4(s32, s16, s16, u16);
extern void func_88307294(void);
extern s16 Envelope_Advance(void *);
extern void func_8830765C(void *, void *, s16, s16, u16);
extern void func_8830780C(void *, s8);
extern void func_88307DE8(void);
extern void func_8004972C();
extern void func_880015F4();
extern s32 func_80008648(void);

void func_88301C00(s32 arg0) {
    u32 dlA;
    s32 posX;
    volatile u32 count; // FAKE: retail keeps count in its stack home
    s32 s2,s3,s4;
    volatile s32 hiY;
    s32 s0, s1;
    u16 s5;
    s32 s6, s7;
    u8 fp;
    s32 v;
    s32 a0, a1;
    u8 *p;
    u8 *q;
    s8 c8;
    u16 w;
    s32 t;
    void *t2; // PORT: a texture (was s32)

    if (func_8830609C() == 0) {
        func_800088DC();
        GW(0xDE000000, (u32)D_80094DE0);
        GW(0xF7000000, 0x10001);
    if (s2) { } // FAKE
        for (s6 = 0, q = D_88308E38; s6 != 4; s6++, q += 0x18) {
    if (s3) { } // FAKE
            if (*(s32 *)q == 1) {
                continue;
            }
            GW(0xF6000000 | (((*(s16 *)(q + 0x10) + *(u16 *)(q + 0x14) - 2) & 0x3FF) << 2) | (((*(s16 *)(q + 0xE) + *(u16 *)(q + 0x12) - 2) & 0x3FF) << 14), (((*(s16 *)(q + 0x10) + 1) & 0x3FF) << 2) | (((*(s16 *)(q + 0xE) + 1) & 0x3FF) << 14));
        }
    if (D_88308E38) { } // FAKE
        if (D_88308E10 != 0) {
            GW(0xF68F80D8, (((0x23E - *(u16 *)((u8 *)D_88601890 + 0x390)) & 0x3FF) << 14) | 0x9C);
        }
        if (func_8830602C() != 0 || D_88308E0F != 0) {
            GW(0xDE000000, (u32)D_80094E38);
            GW(0xE200001C, 0xF0A7008);
            func_8830099C();
        }
        s7 = 0;
        dlA = (u32)D_80094F50;
        goto L_tail;
    }

    s3 = (s32)D_88308DF0;
    w = func_80043064(D_88308DF0);
    if (s4) { } // FAKE
    if (s7) { } // FAKE
    if (w > 0) {
        D_88308DFA = w;
        func_88600C38(D_88308DFA, 0);
        if (D_88308930 == 0 && *(s32 *)D_88601890 >= 4) {
            D_88308E0C = 2;
        }
    }
    if (D_88601890) { } // FAKE
    if (func_886000F0(D_88308DFA) != 0) {
        s4 = D_886017AC;
        switch (D_88308930) {
        case 0:
            if (func_886000F0(D_88308DFA) == 1) {
                D_886017AC = 0;
            }
            D_88308DF4 = func_80043678(D_88308DF0);
            if (func_886000F0(D_88308DFA) == 1) {
                D_886017AC = s4;
                func_886013BC(D_88308DF0, 1);
            }
            break;
        case 1:
            D_88308DEC = func_80043678(D_88308DE8);
            if (func_886000F0(D_88308DFA) == 1) {
                func_88005390(1, *(s16 *)(D_88308DE8 + 4), *(s16 *)(D_88308DE8 + 6));
            }
            break;
        }
    }
    func_800088DC();
    if (D_88308E0A != 0) {
        func_800468A0(D_880068AC);
    } else if (D_88308930 == 2 || D_88308930 == 3 || D_88308E0F != 0 || D_88308E10 != 0) {
        GW(0xDE000000, (u32)D_80094DE0);
        GW(0xF7000000, 0x10001);
        if (D_88308930 == 2 || D_88308930 == 3) {
            p = D_88308E38;
            GW(0xF6000000 | (((*(s16 *)(p + 0x28) + *(u16 *)(p + 0x2C) - 6) & 0x3FF) << 2) | (((*(s16 *)(p + 0x26) + *(u16 *)(p + 0x2A) - 6) & 0x3FF) << 14), (((*(s16 *)(p + 0x28) + 5) & 0x3FF) << 2) | (((*(s16 *)(p + 0x26) + 5) & 0x3FF) << 14));
        }
        if (D_88308E0F != 0) {
            GW(0xF64C045C, 0x4780E8);
        }
        if (D_88308E10 != 0) {
            GW(0xF68F80D8, (((0x23E - *(u16 *)((u8 *)D_88601890 + 0x390)) & 0x3FF) << 14) | 0x9C);
        }
    }

    GW(0xDE000000, (u32)D_80094E38);
    GW(0xE200001C, 0xF0A7008);
    if (D_88308E0A != 0) {
        if (func_8800005C() != 0 || *(u8 *)((u8 *)D_88601890 + 0x38C) >= 0x64) {
    if (D_886017AC) { } // FAKE
            v = func_8004C990(0x10A, 0);
            func_8004D19C(0x3A, 0x15A, v, 0, 0);
        }
    }
    if (s6) { } // FAKE
    if (func_8830602C() != 0 || D_88308E0F != 0) {
        func_8830099C();
    }
    if (D_88308E0E != 0) {
        s2 = 0;
        s0 = 0;
        switch (D_88308930) {
        case 0:
            if (*(s16 *)(D_8860189C + 0xA) != 0 || *(s16 *)(D_8860189C + 0x22) != 0) {
                s0 = 1;
            }
            if (*(u16 *)(D_8860189C + 0xC) - *(u8 *)(D_8860189C + 0xE) != *(s16 *)(D_8860189C + 0xA)) {
                s2 = 1;
            }
    if (s4) { } // FAKE
    if (s2) { } // FAKE
            break;
        case 1:
            s0 = D_88308DFD;
            s2 = D_88308DFE;
            break;
        }
        func_8004D1FC(D_8800ECFC);
        func_8004D27C(D_8800ED04, 0x20, 1);
        func_88000C2C((u16)s0, 0x150, 0x2F, 0x160, 0x2F, s2, 0x160, 0x11A, 0x172, 0x11A);
    }
    GW(0xE200001C, 0xF0A4000);
    if (D_88308E0B != 0) {
        func_88307938(0x43, 0x40, 0xB4, 0x84, 0x43, 0x40, 0xB4, 0x84);
    }
    if (D_88308E0C != 0) {
        func_88307938(0x7C, 0x142, 0x1C3, 0x6C, 0x7C, 0x142, 0x1C3, 0x6C);
    } else {
        if (D_88308930 == 3 || (D_88308930 == 0 && *(s32 *)((u8 *)D_88601890 + 0x244) != 0)) {
            func_88307938(0x7C, 0x142, 0x1C3, 0x6C, 0x1FA, 0x16E, 0x40, 0x36);
        }
        if (D_88308930 == 0) {
            func_88307938(0x7C, 0x142, 0x1C3, 0x6C, (*(s32 *)D_88601890 < 3 && *(s32 *)((u8 *)D_88601890 + 0x244) != 0) ? 0x18E : 0x1C5, 0x144, 0x64, 0x64);
        }
    }
    if (D_88308E0D != 0 && D_88308930 != 1) {
        s2 = 0xF0FFDCFF;
        func_8004D1FC(func_8004C990(0x108, 0));
        s1 = 0x505549FF;
        for (s6 = 0, s4 = 0xD5; s6 != 2; s6++, s4 += 0x1F) {
            GW(0xE7000000, 0);
            if (s6 == 0) {
                if ((*(s32 *)D_88601890 >= 4 && *(u8 *)((u8 *)D_88601890 + 0x38E) != 0x1A) || D_88308930 == 3) {
                    GW(0xFB000000, s1);
                } else {
                    GW(0xFB000000, s2);
                }
            } else {
                if (D_88308930 == 2) {
                    GW(0xFB000000, s1);
                } else {
                    GW(0xFB000000, s2);
                }
            }
            GfxRect_DrawTextured(0x43, s4, 0xB4, 0x1F, -0x10, -0x10, 0x400, 0x400, 0);
        }
    }
    s2 = 0xF0FFDCFF;
    switch (D_88308930) {
    case 0: {
        func_80006F70(&D_800D0510, 0x137, 0x40, 0x108, 0xD2);
        if (*(s16 *)(D_8860189C + 0x22) == 0) {
            count = 7;
        } else {
            count = 8;
        }
        GW(0xE7000000, 0);
        GW(0xFB000000, s2);
        if (*(s32 *)D_88601890 >= 4) {
            s1 = 5;
        } else {
            s1 = 4;
        }
        s1 = func_8004C990(0x108, s1);
        func_8004D1FC(s1);
        s4 = 0x40 - *(s16 *)(D_8860189C + 0x22);
        s6 = 0;
        if (s6 < (u32)count) {
            s7 = hiY;
            do {
                if (*(s16 *)(D_8860189C + 0xA) + s6 == *(s16 *)(D_8860189C + 8)) {
                    s7 = s4;
                } else {
                    GfxRect_DrawTextured(0x137, s4, 0x108, *(s16 *)(s1 + 2), -0x10, -0x10, 0x400, 0x400, 0);
    if (s1) { } // FAKE
                }
            } while (s6++, s4 += 0x1E, s6 < (u32)count);
            hiY = s7;
        }
        s6 = 0;
        s7 = hiY;
        GW(0xE7000000, 0);
        GW(0xFB000000, 0x5AB4FFFF);
        GfxRect_DrawTextured(0x137, s7, 0x108, *(s16 *)(s1 + 2), -0x10, -0x10, 0x400, 0x400, 0);
        if (!((u32)count < D_88601896)) {
            count = D_88601896;
        }
        func_88002BA0(0xFF, 0xFF, 0xFF);
        if (*(s32 *)D_88601890 >= 4) {
            s2 = 0x14B;
        } else {
            s2 = 0x18C;
        }
        for (s7 = 0; s7 < 2; s7++) {
    if (s7) { } // FAKE
            s3 = 0;
            if (s7 == 0) {
                s0 = func_8004C990(0x109, 6);
            } else {
                s0 = func_8004C990(0x109, 0);
            }
            func_8004D1FC(s0);
            s4 = 0x42 - *(s16 *)(D_8860189C + 0x22);
            if (count != 0) {
                s1 = 0;
                do {
                    s5 = **(u16 **)(*(s32 *)&D_88601898 + *(s16 *)(D_8860189C + 0xA) * 4 + s1);
    if (s1) { } // FAKE
                    if (s7 == 0) {
                        if (func_886000F0((u16)s5) != 2) {
                            continue;
                        }
                    } else {
                        if (func_886000F0((u16)s5) != 3) {
                            continue;
                        }
                    }
                    if (*(s16 *)(D_8860189C + 0xA) + s6 == *(s16 *)(D_8860189C + 8)) {
                        s3 = s4;
                    } else {
                        GfxRect_DrawTextured(s2, s4, *(s16 *)(s0 + 0), *(s16 *)(s0 + 2), -0x10, -0x10, 0x400, 0x400, 0);
                    }
                } while (s6++, s1 += 4, s4 += 0x1E, s6 < (u32)count);
                s6 = 0;
            }
            if (s3 != 0) {
                posX = (s16)s2;
                if (s7 == 0) {
                    t2 = func_8004C990(0x109, D_88308740[D_88308E05] + 6);
                } else {
                    t2 = func_8004C990(0x109, D_88308740[D_88308E05]);
                }
                func_8004D1FC(t2);
                if (D_88308E05 >= 0xC) {
                    v = *(u16 *)t2;
                    a0 = -0x400;
                    a1 = v << 5;
                } else {
                    a1 = 0;
                    a0 = 0x400;
                    v = *(u16 *)t2;
                }
                GfxRect_DrawTextured((s16)posX, s3, v, *(s16 *)(t2 + 2), a1 - 0x10, -0x10, a0, 0x400, 0);
            }
        }
        if (arg0 != 0 && arg0 != 2) {
            D_88308E05 = D_88308E05 + 1;
            if (D_88308E05 >= 0x10) {
                D_88308E05 = 0;
            }
        }
        if (*(s32 *)D_88601890 >= 4) {
            GW(0xE7000000, 0);
            GW(0xE200001C, 0x504240);
            s4 = 0x44 - *(s16 *)(D_8860189C + 0x22);
            if (count != 0) {
                s2 = 0;
                do {
                    v = func_886000C8(**(u16 **)(*(s32 *)&D_88601898 + *(s16 *)(D_8860189C + 0xA) * 4 + s2));
                    func_88308530(0x1E4, s4, v + 0x60);
                } while (s6++, s2 += 4, s4 += 0x1E, s6 < (u32)count);
                s6 = 0;
            }
        }
        dlA = (u32)D_80094F50;
        GW(0xDE000000, (u32)D_80094F50);
        func_800498C4();
        if (*(s32 *)D_88601890 >= 4) {
            func_800496A4(8, 2);
            s0 = func_8004B7A4(0xC9);
            s4 = 0x44 - *(s16 *)(D_8860189C + 0x22);
            for (; s6 < (u32)count; s6++, s4 += 0x1E) {
                func_80048E30(D_8800687C, 0x172, s4, s0, 1);
            }
        } else {
            s8 buf218[8];
            func_800496A4(4, 2);
            s4 = 0x46 - *(s16 *)(D_8860189C + 0x22);
            if (count != 0) {
                s1 = 0;
                do {
    if (D_8860189C) { } // FAKE
                    s0 = **(u16 **)(*(s32 *)&D_88601898 + *(s16 *)(D_8860189C + 0xA) * 4 + s1);
                    if (s0 >= 0xFE) {
                        s0 = 0xC9;
                    }
                    func_88000EC0(buf218, (s16)s0, 1);
                    s2 = 0x153;
                    for (t = 2; t >= 0; t--, s2 += 0xD) {
    if (s2) { } // FAKE
    if (s3) { } // FAKE
                        func_80049628(s2, s4, buf218[t] + 0x30);
                    }
                } while (s6++, s1 += 4, s4 += 0x1E, s6 < (u32)count);
                s6 = 0;
            }
            func_800496A4(8, 2);
            s4 = 0x44 - *(s16 *)(D_8860189C + 0x22);
            s6 = 0;
            for (; s6 < (u32)count; s6++, s4 += 0x1E) {
                s5 = **(u16 **)(*(s32 *)&D_88601898 + *(s16 *)(D_8860189C + 0xA) * 4 + s6 * 4);
                if (s5 >= 0xFE) {
                    s5 = 0xC9;
                }
                if (func_886000F0((u16)s5) != 0) {
                    v = func_8004B7A4(s5);
                    func_80048E30(D_8800687C, 0x1AE, s4, v, 1);
                }
            }
        }
        func_80006F70(&D_800D0510, 0, 0, 0x280, 0x1E0);
        if (D_88308E0C != 0) {
            u8 buf1D8[0x40];
            func_800496A4(8, 1);
            if (*(s32 *)D_88601890 >= 4) {
                if (*(u8 *)((u8 *)D_88601890 + 0x38E) == 0x1A) {
                    t = func_886000C8(D_88308DFA);
                    v = func_8004C874(0x28, t + 0x27);
                    func_80049064(0x122, 0x17D, 1, v);
                }
            } else if (*(s32 *)((u8 *)D_88601890 + 0x244) != 0) {
    if (s6) { } // FAKE
                v = func_8004C874(0x28, 0x18);
    if (s6) { } // FAKE
                func_80048E30(D_8800687C, 0x8E, 0x14C, v, 1);
                if (D_88601895 == 0 || (c8 = func_88307AD0(0, 0), c8 == func_88307AD0(1, 0))) {
                    s0 = func_8004C874(0xD, 1);
                    v = func_88307BCC(0, 0);
                    func_800495F8(0x8E, 0x176, 0, D_883088DC, s0, v);
                } else {
                    s1 = func_8004C874(0xD, 1);
                    s2 = func_88307BCC(0, 0);
                    t2 = func_8004C874(0xD, 0x16);
                    v = func_88307BCC(1, 0);
                    func_800495F8(0x8E, 0x176, 0, D_883088E4, s1, s2, t2, v);
                }
                func_8004C594(1, D_88601896);
                v = func_8004C8A0(buf1D8, 0x40, 0x28, 0x19);
                func_80048E30(D_8800687C, 0x8E, 0x190, v, 1);
            } else {
                func_8004989C(0x1A);
                v = func_8004C874(0x28, 0x17);
                func_80048E30(D_8800687C, 0xAE, 0x161, v, 1);
            }
        }
        if (D_88308E0B != 0) {
            func_88300640();
        }
        func_800499EC();
        a0 = *(s32 *)D_88601890;
        if ((a0 < 3 && *(s32 *)((u8 *)D_88601890 + 0x244) != 0) || (a0 >= 4 && D_88308E0C != 0)) {
            GW(0xDE000000, (u32)D_80094E38);
            if (*(s32 *)D_88601890 < 3 && *(s32 *)((u8 *)D_88601890 + 0x244) != 0) {
                func_8830088C();
            } else {
                t2 = func_886000C8(D_88308DFA);
                v = func_8004C874(0x28, t2 + 0x27);
                func_8830865C(0x122, 0x15F, 1, v);
            }
            GW(0xDE000000, (u32)dlA);
        }
        s7 = D_8800687C;
        break;
    }
    case 1: {
        if (func_88300550() != 0) {
            GW(0xE7000000, 0);
            GW(0xFB000000, 0xBED2C8FF);
            for (s6 = 0; s6 != 3; s6++) {
                if (D_88308E06[s6] != 0 && s6 != D_88308DFC) {
                    func_883005B8(s6);
                }
            }
            if (D_88308E06[D_88308DFC] != 0) {
                GW(0xE7000000, 0);
                GW(0xFB000000, 0x8CA0FFFF);
                func_883005B8(D_88308DFC);
            }
        }
        if (*(s32 *)D_88601890 >= 4 && D_88308E0C != 0) {
            GW(0xE7000000, 0);
            GW(0xFB000000, -1);
            GW(0xE200001C, 0x504240);
            v = func_886000C8(D_88308DFA);
            v = func_8004C874(0x28, v + 0x27);
            func_8830865C(0x15D, 0x15F, 1, v);
        } else if (*(s32 *)D_88601890 < 3 && D_88308E0B != 0) {
            s5 = D_88308DF8[0];
            if (s5 >= 0xFE) {
                s5 = 0xC9;
            }
            if (func_886000F0((u16)s5) >= 2) {
                s8 pair[2];
    if (s6) { } // FAKE
                GW(0xE7000000, 0);
                GW(0xFB000000, -1);
                GW(0xE200001C, 0xF0A7008);
                s1 = s5 & 0xFF;
                pair[0] = func_8006397C(s1 & 0xFF);
                pair[1] = func_800639C0(s1 & 0xFF);
                if (pair[0] == pair[1]) {
                    func_88600170(0xD5, 0x48, pair[0]);
                } else {
                    func_88600170(0xBF, 0x48, pair[0]);
                    func_88600170(0xD5, 0x48, pair[1]);
                }
            }
        }
    if (s2) { } // FAKE
        if (D_88308E0B != 0 || D_88308E0C != 0) {
            s5 = D_88308DF8[0];
            if (s5 >= 0xFE) {
                s5 = 0xC9;
            }
            func_800498C4();
            if (D_88308E0B != 0) {
    if (D_88601890) { } // FAKE
                if (*(s32 *)D_88601890 >= 4) {
                    func_88300640();
                } else {
                    s0 = s5;
                    func_800496A4(0x10, 1);
                    v = func_8004B7A4(s0);
                    func_80049064(0x9D, 0x60, 1, v);
                    func_800496A4(4, 0);
                    if (func_886000F0((u16)s5) >= 2) {
                        s1 = s0 - 1;
                        v = func_8004C874(2, s1);
                        func_80049064(0xCC, 0x98, 2, v);
                        s3 = func_8004C874(3, s1);
                        func_80049064(0xCC, 0xAC, 2, s3);
                    } else {
                        s1 = func_8004C874(0x28, 0x27);
                        func_80049064(0xCC, 0x98, 2, s1);
                        func_80049064(0xCC, 0xAC, 2, s1);
                        s1 = s0 - 1;
                    }
                    func_80049668(1);
                    s3 = func_8004C874(0xD, 0x11);
                    func_800495F8(0x51, 0x4A, 0, D_883088F0, s3, s0);
                    s0 = func_8004C874(1, s1);
                    v = func_8004C874(0x28, 6);
                    func_800495F8(0x51, 0x84, 0, D_883088F8, s0, v);
                    for (s6 = 0, s4 = 0x98; s6 != 2; s6++, s4 += 0x14) {
                        v = func_8004C874(0x28, s6 + 7);
                        func_80048E30(D_8800687C, 0x51, s4, v, 1);
                        v = func_8004C874(0x28, s6 + 9);
                        func_80048E30(D_8800687C, 0xCF, s4, v, 1);
                    }
                }
            }
            if (D_88308E0C != 0) {
                if (*(s32 *)D_88601890 >= 4) {
                    if (*(u8 *)((u8 *)D_88601890 + 0x38E) == 0x1A) {
                        func_800496A4(8, 1);
                        v = func_886000C8(D_88308DFA);
                        v = func_8004C874(0x28, v + 0x27);
                        func_80049064(0x15D, 0x17D, 1, v);
                    }
                } else {
                    func_800496A4(0x10, 1);
                    if (func_886000F0((u16)s5) >= 2) {
                        func_8004989C(0x20);
                        s1 = s5 - 1;
                        v = func_8004C874(D_88308934, s1);
                        func_80048E30(D_8800687C, 0x8E, 0x14C, v, 1);
                    } else {
                        v = func_8004C874(0x28, 0x26);
                        func_80049064(0x15D, 0x16C, 1, v);
                    }
                }
            }
            func_800499EC();
        }
        dlA = (u32)D_80094F50;
        s7 = D_8800687C;
        break;
    }
    case 2: {
        s32 y_s3;
        GW(0xDE000000, (u32)D_80094E38);
        func_88307468();
        s6 = 0;
        posX = 0x4B;
        if (D_88308EB0 > 0) {
    if (D_88308EB1) { } // FAKE
            y_s3 = hiY;
            do {
    if (c8) { } // FAKE
                if (s6 == 0 && func_8800005C() != 0) {
                    continue;
                }
    if (D_88308E10) { } // FAKE
                a0 = s6 * 3;
                if (s6 == D_88308EB1) {
                    y_s3 = posX;
                }
                GW(0xE7000000, 0);
    if (s2) { } // FAKE
                GW(0xFA000000, COLPS(D_88308750 + a0));
                GW(0xFB000000, COLPS(D_88308768 + a0));
                func_883074E4(0, 0x174, posX, 0xC5);
            } while (s6++, posX += 0x33, s6 < D_88308EB0);
            s6 = 0;
            hiY = y_s3;
        }
        y_s3 = hiY;
        GW(0xE7000000, 0);
        {
            Gfx *g = D_800D0510++;
            g->words.w0 = 0xFA000000;
            c8 = Envelope_Advance(D_88308E18);
            p = D_88308750 + D_88308EB1 * 3;
            g->words.w1 = ((u32)((c8) & 0xFF)) | ((u32)((p[0xD]) & 0xFF) << 16) | ((u32)((p[0xE]) & 0xFF) << 8) | ((u32)((p[0xC]) & 0xFF) << 24);
        }
        GW(0xFB000000, COLPS(D_88308768 + D_88308EB1 * 3 + 0xC));
        func_883074E4(1, 0x174, y_s3, 0xC5);
    if (posX) { } // FAKE
        func_88307294();
        dlA = (u32)D_80094F50;
        GW(0xDE000000, (u32)D_80094F50);
        func_800498C4();
        func_800496A4(4, 3);
        posX = 0x55;
        if (D_88308EB0 > 0) {
            s6 = 0;
            do {
                if (s6 == 0 && func_8800005C() != 0) {
                    continue;
                }
                v = func_8004C874(0x28, s6 + 0x11);
                func_80049064(0x1D5, posX, 1, v);
            } while (s6++, posX += 0x33, s6 < D_88308EB0);
        }
    if (s6) { } // FAKE
        if (D_88308E0C != 0) {
            func_800496A4(8, 1);
            v = func_8004C874(0x28, 0);
            func_80048E30(D_8800687C, 0x8E, 0x14C, v, 1);
            v = func_8004C874(0x28, D_88308EB1 + 0x11);
            func_80048E30(D_8800687C, 0x8E, 0x177, v, 1);
            func_800496A4(4, 1);
            v = func_8004C874(0x28, D_88308EB1 + 0x1B);
            func_80048E30(D_8800687C, 0x8E, 0x191, v, 1);
        }
        if (D_88308E0B != 0) {
            func_88300640();
        }
        func_800499EC();
        s7 = D_8800687C;
        break;
    }
    case 3: {
        fp = Envelope_Advance(D_88308E18) & 0xFF;
    if (s2) { } // FAKE
        GW(0xDE000000, (u32)D_80094E38);
    if (fp) { } // FAKE
        func_8004D1FC(D_8830893C);
    if (s2) { } // FAKE
        func_8004D27C(D_88308940, 0x100, 1);
        func_8830765C(D_8830893C, D_88308940, 0x185, 0x59, 0x1E);
        func_8830765C(D_8830893C, D_88308940, 0x185, 0x91, 0x1E);
        for (s6 = 0; s6 < 2; s6++) {
            s32 dl;
            if (s6 == D_88308EB1) {
                dl = D_88308948[func_88300A78()];
            } else {
                dl = D_88308948[4];
            }
            func_8830780C(dl, (s8)s6);
        }
        func_88307468();
        GW(0xFA000000, -1);
    if (s2) { } // FAKE
    if (hiY) { } // FAKE
        s1 = (s32)D_88308780;
        s3 = hiY;
        for (s6 = 0, s4 = 0xB7; s6 < 2; s6++, s1 += 3, s4 += 0x29) {
            if (s6 + 2 == D_88308EB1) {
                s3 = s4;
            }
            GW(0xE7000000, 0);
            GW(0xFB000000, COLPS((u8 *)s1));
            func_883074E4(0, 0x174, s4, 0xC5);
        }
        switch (D_88308EB1) {
        case 0:
        case 1:
            GW(0xE7000000, 0);
            GW(0xFA000000, (fp & 0xFF) | 0xFFFFFF00);
            GW(0xFB000000, 0xFF0000FF);
            func_8830780C(D_88308948[5], D_88308EB1);
            break;
        case 2:
        case 3:
            GW(0xE7000000, 0);
            GW(0xFA000000, (fp & 0xFF) | 0xFFFFFF00);
            GW(0xFB000000, COLPS(D_88308780 + D_88308EB1 * 3));
            func_883074E4(1, 0x174, s3, 0xC5);
            break;
        }
        func_88307294();
        func_8830088C();
        dlA = (u32)D_80094F50;
        GW(0xDE000000, (u32)D_80094F50);
        func_800498C4();
        if (D_88308E0C != 0) {
            func_800496A4(8, 1);
            func_8004989C(0x1A);
            if (D_88308E02 > 0) {
                v = func_8004C874(0x28, 0x23);
                func_80048E30(D_8800687C, 0x8E, 0x176, v, 1);
            } else if (D_88308E00 > 0) {
                v = func_8004C874(0x28, 0x25);
                func_80048E30(D_8800687C, 0x8E, 0x14C, v, 1);
            } else {
                v = func_8004C874(0x28, 2);
                func_80048E30(D_8800687C, 0x8E, 0x14C, v, 1);
                v = func_8004C874(0x28, 0x1A);
                func_80048E30(D_8800687C, 0x8E, 0x176, v, 1);
            }
        }
        s7 = D_8800687C;
        func_800496A4(4, 3);
        func_88307DE8();
        s1 = (s32)D_8830878C;
        for (s6 = 0, s2 = (s32)D_883087A4; s6 != 4; s6++, s1 += 3, s2 += 3) {
            GW(0xE7000000, 0);
            if (s6 == 0) {
                GW(0xFC309661, 0x552EFF7F);
            }
            if (s6 == D_88308EB1) {
                s32 r, g, b;
                f32 f, fg;

#define a0 t
                a1 = 0xFF - fp;
    if (s2) { } // FAKE
                a0 = fp;
                r = CMIXV(f, (u8 *)s1, 0);
                g = CMIXV(fg, (u8 *)s1, 1);
                b = CMIXN(f, (u8 *)s1, 2);
    if (b) { } // FAKE
                gDPSetPrimColor(D_800D0510++, 0, 0, r, g, b, 0xFF);
                a0 = fp;
    if (t) { } // FAKE
                r = CMIXV(fg, (u8 *)s2, 0);
                g = CMIXV(f, (u8 *)s2, 1);
                b = CMIXN(fg, (u8 *)s2, 2);
    if (D_88601890) { } // FAKE
    if (s2) { } // FAKE
    if (b) { } // FAKE
                gDPSetEnvColor(D_800D0510++, r, g, b, 0xFF);
#undef a0
            } else {
                GW(0xFA000000, COLPS((u8 *)s1));
                GW(0xFB000000, COLPS((u8 *)s2));
            }
            switch (s6) {
            case 0:
                v = func_8004C874(0x28, 0x21);
                func_80048E30(D_8800687C, 0x176, 0x48, v, 1);
                break;
            case 1:
                v = func_8004C874(0x28, 0x22);
                func_80048E30(D_8800687C, 0x176, 0x80, v, 1);
                break;
            case 2:
                v = func_8004C874(0x28, 0x15);
                func_80049064(0x1D5, 0xC1, 1, v);
                break;
            case 3:
                v = func_8004C874(0x28, 0x16);
                func_80049064(0x1D5, 0xEA, 1, v);
                break;
            }
        }
        func_800499EC();
        break;
    }
    default:
        dlA = (u32)D_80094F50;
        s7 = D_8800687C;
        break;
    }

L_tail:
    v = D_88308E0D;
    if ((v != 0 && D_88308930 != 1) || (D_88308E10 != 0 && D_88308E50 == 1)) {
        goto L_4464;
    }
    goto L_48F0;
L_4464:
    func_800498C4();
    if (D_88308E10 != 0 && D_88308E50 == 1) {
        s32 txtId;
        switch (*(s32 *)D_88601890) {
        case 0:
            txtId = 0xB;
            break;
        case 1:
            txtId = 0xC;
            break;
        case 2:
            txtId = 0xD;
            break;
        case 4:
            txtId = 0xE;
            break;
        case 5:
            txtId = 0xF;
            break;
        }
        func_800496A4(4, 1);
        v = func_8004C874(0x28, txtId);
        func_80049064(0x23E, 0x27, 2, v);
    }
    if (D_88308E0D != 0 && D_88308930 != 1) {
        func_800496A4(8, 1);
        if (*(s32 *)D_88601890 >= 4) {
            if (*(u8 *)((u8 *)D_88601890 + 0x38E) == 0x1A) {
                s0 = func_8004C874(0x28, 0x1F);
            } else {
                s0 = 0;
            }
        } else {
            s0 = func_8004C874(0x28, 1);
        }
        if (s0 != 0) {
            switch (D_88308930) {
            case 0:
            case 2:
                func_8004972C(0xFF, 0xFF, 0xFF, 0xFF);
                break;
            case 3:
                func_8004972C(0x6E, 0x6E, 0x6E, 0xFF);
                break;
            }
            func_80048E30(D_8800687C, 0x7D, 0xDA, s0, 1);
        }
        switch (D_88308930) {
        case 0:
        case 3:
            func_8004972C(0xFF, 0xFF, 0xFF, 0xFF);
            break;
        case 2:
            func_8004972C(0x6E, 0x6E, 0x6E, 0xFF);
            break;
        }
        if (*(s32 *)D_88601890 >= 4) {
            t2 = 0x20;
        } else {
            t2 = 2;
        }
        v = func_8004C874(0x28, t2);
        func_80048E30(D_8800687C, 0x7D, 0xF9, v, 1);
    }
    func_800499EC();
    if (D_88308E0D != 0 && D_88308930 != 1) {
        GW(0xDE000000, (u32)D_80094E38);
    if (D_88308930) { } // FAKE
        GW(0xE200001C, 0xF0A7008);
        if (!(*(s32 *)D_88601890 >= 4 && *(u8 *)((u8 *)D_88601890 + 0x38E) != 0x1A)) {
    if (v) { } // FAKE
            if (D_88308930 == 3) {
                GW(0xE7000000, 0);
                GW(0xFB000000, 0x6E6E6EFF);
            }
            func_8004D19C(0x59, 0xD8, D_8800ECD0, 0, 0);
        }
        GW(0xE7000000, 0);
        switch (D_88308930) {
        case 0:
        case 3:
            GW(0xFB000000, -1);
            break;
        case 2:
            GW(0xFB000000, 0x6E6E6EFF);
            break;
        }
        if (*(s32 *)D_88601890 >= 4) {
            func_800459AC((u8 *)&D_88308968, 0, 2, 0x18, 0x18, 1, 0, 2, 2, 0, 0, 0, 0);
            GfxRect_DrawTextured(0x59, 0xF7, 0x18, 0x18, 0, 0, 0x400, 0x400, 0);
        } else {
            func_8004D19C(0x59, 0xF7, D_8800ECCC, 0, 0);
        }
    }
L_48F0:
    if (func_8830609C() != 0) {
        switch (D_88308930) {
        case 0:
            if (func_886000F0(D_88308DFA) != 0) {
                s32 tex;
                u32 pal;
                s32 step;
                s32 x;
                s32 i;
                s32 y;
                s32 lrs0;
    if (D_88308960) { } // FAKE

                i = 0;
                pal = (s32)func_8004CA60((u8 *)D_88308960);
                GW(0xDE000000, (u32)D_80094EC0);
                GW(0xE2001E01, 0);
                count = 10;
                step = (u16)((*(u16 *)D_88308960 * 5 * 2) >> 1);
    if (D_88308DF4) { } // FAKE
                if (*(s32 *)D_88601890 < 3 && *(s32 *)((u8 *)D_88601890 + 0x244) != 0) {
                    s2 = 0x18E;
    if (s2) { } // FAKE
                } else {
                    s2 = 0x1C5;
                }
                x = (s16)s2;
                y = 0x144;
                lrs0 = 999;
    if (pal) { } // FAKE
                tex = D_88308DF4;
                do {
                    GW(0xFD100000, tex);
                    GW(0xF5100000, 0x7080200);
                    GW(0xE6000000, 0);
                    gDPLoadBlock(D_800D0510++, 7, 0, 0, lrs0, 0x52);
                    GW(0xE7000000, 0);
                    GW(0xF5103200, 0x80200);
                    gDPSetTileSize(D_800D0510++, 0, 0, 0, 0x18C, 0x24);
                    GW(0xFD900000, pal);
                    GW(0xF5900100, 0x7080200);
                    GW(0xE6000000, 0);
                    gDPLoadBlock(D_800D0510++, 7, 0, 0, ((*(u16 *)D_88308960 * 5 * 2 + 1) >> 1) - 1, 0);
                    GW(0xE7000000, 0);
                    GW(0xF5880000 | ((((*(u16 *)D_88308960 + 7) >> 3) & 0x1FF) << 9) | 0x100, 0x1080200);
                    gDPSetTileSize(D_800D0510++, 1, 0, 0, (*(u16 *)D_88308960 - 1) << 2, 0x24);
                    GfxRect_DrawTextured((s16)x, y, 0x64, 0xA, -0x10, -0x10, 0x400, 0x400, 0x100000);
                    i++;
                    tex += 0x7D0;
                    y += 0xA;
                    pal += step * 2;
                } while ((u32)i < (u32)count);
                GW(0xE7000000, 0);
                GW(0xE3000A01, 0);
                GW(0xE200001C, 0x504240);
                GW(0xFC309661, 0x552EFF7F);
                GW(0xFA000000, -1);
                GW(0xFB000000, -1);
                func_8004D19C((*(s32 *)D_88601890 < 3 && *(s32 *)((u8 *)D_88601890 + 0x244) != 0) ? 0x19F : 0x1D6, 0x152, D_88308964, 0, 0);
            }
            break;
        case 1:
            GW(0xDE000000, (u32)D_80094E00);
            func_880015F4(0x137, 0x40, 0x108, 0xD2, D_88308DEC, 0, 2, 0);
            break;
        }
    }
    GW(0xDE000000, (u32)dlA);
    func_80008648();
}

#undef GW
#undef COLP00
#undef COLP01
#undef COLP02
#undef COLP03
#undef COLP04
#undef COLP05
#undef COLP06
#undef COLP07
#undef COLP08
#undef COLP09
#undef COLP10
#undef COLP11
#undef COLP12
#undef COLP13
#undef COLP14
#undef COLP15
#undef COLP16
#undef COLPS
#undef COLP17
#undef COLP18
#undef COLP19
#undef COLP20
#undef COLP21
#undef COLP22
#undef COLP23
#undef COL
#undef COLB
#undef CMIXV
#undef CMIXN
#undef CMIX
#undef a0

/* mkdraft:func_88304E60 begin */
extern s32 func_80001FF0(void);
extern void StageFade_StartFromOpaque(s32);
extern void func_80064D28(void);
extern void func_88301C00(s32);
extern f32 D_88308920;

void func_88304E60(void) {
    u16 count;
    s32 i;
    count = (u16)((f32)func_80001FF0() * D_88308920 / 2);
    StageFade_StartFromOpaque(count);
    if (count != 0) {
        i = 0;
        do {
            func_80064D28();
            func_88301C00(0);
            i++;
        } while (i != count);
    }
}
/* mkdraft:func_88304E60 end */

#ifndef M2C_FIELD /* sweep: m2c --valid-syntax helpers (mirrors mkdraft.py) */
#define M2C_UNK s32
#define M2C_UNK8 s8
#define M2C_UNK16 s16
#define M2C_UNK32 s32
#define M2C_UNK64 s64
#define M2C_FIELD(expr, type, offset) (*(type)((u8*)(expr) + (offset)))
#define M2C_BITWISE(type, expr) ((type)(expr))
#define M2C_ERROR(desc) 0
#define M2C_TRAP_IF(cond) ((void)0)
#define M2C_BREAK() ((void)0)
#define M2C_SYNC() ((void)0)
#define M2C_CARRY 0
#define M2C_STRUCT_COPY(dst, src) ((dst) = (src))
#endif

void func_88300B48(void);
extern s32 D_88006860;
extern u8 *D_88308DE8;
extern s32 D_886017AC;

void func_88304F5C(void) {
    D_886017AC = 1;
    M2C_FIELD(D_88308DF0, u16 *, 0) = (u16) (M2C_FIELD(D_88308DF0, u16 *, 0) | 4);
    M2C_FIELD(D_88308DE8, u16 *, 0) = (u16) (M2C_FIELD(D_88308DE8, u16 *, 0) | 4);
    M2C_FIELD(D_88308DE8, u16 *, 0) = (u16) (M2C_FIELD(D_88308DE8, u16 *, 0) | 2);
    M2C_FIELD(M2C_FIELD(D_88308DF0, u8 **, 0x1C), s32 *, 0x4C) = 0x10000;
    M2C_FIELD(M2C_FIELD(D_88308DE8, u8 **, 0x1C), s32 *, 0x4C) = 0x10000;
    if (D_88006860 == 1) {
        do {
            func_80064D28();
            func_88300B48();
            func_88301C00(1);
        } while (D_88006860 == 1);
    }
}

extern u8 D_88308E38[];
extern u8 D_88308E98[];
extern u8 *D_88308DE8;
extern void *D_88308DF0;
extern s32 D_88006860;
extern s32 D_886017AC;

extern s32 func_80001FF0(void);
extern f32 D_88308924;
extern void func_80064D28(void);
extern void func_88301C00(s32);
extern void func_88300AC4(u16);
extern void StageFade_StartFromTransparent(s32);
extern void func_88600020();



void func_88305020(void) {
    u8 *ptr;
    u8 *end;
    s32 delay_frames;
    s32 i;

    delay_frames = (u16)((f32)func_80001FF0() * D_88308924 / 2);
    D_886017AC = 0;
    *(u16 *)((u8 *)D_88308DF0 + 0) &= ~4;
    *(u16 *)((u8 *)D_88308DE8 + 0) &= ~4;
    *(u16 *)((u8 *)D_88308DE8 + 0) &= ~2;
    *((s32 *)(*(u8 **)((u8 *)D_88308DF0 + 0x1C) + 0x4C)) = 0;
    *((s32 *)(*(u8 **)((u8 *)D_88308DE8 + 0x1C) + 0x4C)) = 0;
    func_88300AC4((D_88006860 ^ 7) == 0);
    // Same source line on purpose: as1 breaks scheduling ties by .loc line, so
    // the loop preheader emits its two address chains in target order only while
    // both pointer initializations are tied.
    ptr = (u8 *)D_88308E38; end = (u8 *)D_88308E98;
    do {
        ptr[4] = 1;
        ptr += 0x18;
    } while (ptr < end);
    StageFade_StartFromTransparent(delay_frames);
    if (delay_frames != 0) {
        i = 0;
        do {
            func_80064D28();
            func_88301C00(2);
            i++;
        } while (i != delay_frames);
    }
    if (D_88006860 == 2 || D_88006860 == 3) {
        func_88600020(D_88308DE8);
    }
}

// PORT: main_pool_push_state is declared in main_pool.h
#ifndef M2C_FIELD /* m2c --valid-syntax helpers */
#define M2C_UNK s32
#define M2C_UNK8 s8
#define M2C_UNK16 s16
#define M2C_UNK32 s32
#define M2C_UNK64 s64
#define M2C_FIELD(expr, type, offset) (*(type)((u8*)(expr) + (offset)))
#define M2C_BITWISE(type, expr) ((type)(expr))
#define M2C_ERROR(desc) 0
#define M2C_TRAP_IF(cond) ((void)0)
#define M2C_BREAK() ((void)0)
#define M2C_SYNC() ((void)0)
#define M2C_CARRY 0
#define M2C_STRUCT_COPY(dst, src) ((dst) = (src))
#endif

M2C_UNK Audio_InitializeBufferMemory(M2C_UNK *);    /* extern */
u8 *ModelPreview_Create(s32, M2C_UNK, M2C_UNK);     /* extern */
/* PORT: Util_Malloc is declared in port_types.h */                           /* extern */
M2C_UNK func_80042D74(void *, M2C_UNK *);           /* extern */
M2C_UNK func_80042FE4(u8 *, u16);                   /* extern */
M2C_UNK func_8004C948(M2C_UNK);                     /* extern */
/* PORT: func_8004D690 is declared in port_types.h */                         /* extern */
s32 func_8800005C();                                /* extern */
void func_88000288(void *, s32, s32, s32, s32, s32, s32, s32); /* extern */
s16 func_88002958(M2C_UNK *, M2C_UNK, M2C_UNK, M2C_UNK); /* extern */

M2C_UNK func_88005048();                            /* extern */
M2C_UNK func_88305B84();                            /* extern */
void func_88306B24(void);                           /* extern */
M2C_UNK func_88307C2C();                            /* extern */
void func_88308080(void);
M2C_UNK func_88600270();                            /* extern */
M2C_UNK func_88600CC8(u16);                         /* extern */
extern s32 D_80128C64;
extern u8 D_8800686C;
extern s32 D_880068AC;
extern M2C_UNK D_880068C0;
extern s32 D_8800ECCC;
extern s32 D_8800ECD0;
extern s32 D_8800ECFC;
extern s32 D_8800ED04;
extern s32 D_88308930;
extern s32 D_8830893C;
extern s32 D_88308940;
extern s32 D_88308948[5];
extern s32 D_8830895C;
extern s32 D_88308960;
extern s32 D_88308964;
extern M2C_UNK D_88308968;
extern s8 D_88308DFC;
extern s16 D_88308E02;
extern s8 D_88308E05;


extern s32 D_88308EA4;
extern s32 D_88308EA8;
extern s32 D_88308EAC;
extern M2C_UNK func_88005714;
extern M2C_UNK func_886014D8;





void func_883051E4(s32 arg0, s32 arg1) {
    u32 i;
    s32 sp58[5];

    D_88006860 = 1;
    if (arg0 == 0) {
        D_88601890 = Util_Malloc(0x394);
        Audio_InitializeBufferMemory(&D_880068C0);
        if (func_8800005C() != 0) {
            M2C_FIELD(D_88601890, s32 *, 0) = 1;
            *D_88308DF8 = 1;
        } else {
            M2C_FIELD(D_88601890, s32 *, 0) = 0;
            *D_88308DF8 = 0x98;
        }
        func_88308080();
    } else {
        *D_88308DF8 = (u16) arg1;
    }
    func_8004C8C0(0x14E);
    D_88308938 = func_8004C990(0x14E, 2);
    func_8004C8C0(0x14F);
    D_8830893C = func_8004C990(0x14F, 0);
    D_88308940 = func_8004C990(0x14F, 1);
    func_8004C8C0(0x1C7);
    D_88308EA8 = func_8004C990(0x1C7, 0);
    D_88308EAC = func_8004C990(0x1C7, 1);
    func_8004C8C0(0xC4);
    D_88308EA4 = func_8004C990(0xC4, 1);
    func_8004C8C0(0x32);
    D_8800ECD0 = func_8004C990(0x32, 1);
    D_8800ECCC = func_8004C990(0x32, 0);
    func_8004C8C0(0x33);
    _bcopy(func_8004CA60(func_8004C990(0x33, 0)), &D_88308968, 0x480);
    func_8004C948(0x33);
    func_8004C8C0(0x125);
    D_8800ECFC = func_8004C990(0x125, 0);
    D_8800ED04 = func_8004C990(0x125, 1);
    func_8004C8C0(0x108);
    func_8004C8C0(0x10A);
    func_8004C8C0(0x10B);
    func_8004C8C0(0x7B);
    func_8004C8C0(0x124);
    for (i = 0; (u32) i < 5U; i++) {
        D_88308948[i] = func_8004C990(0x124, i);
    }
    D_8830895C = func_8004C990(0x124, 5);
    func_8004C8C0(0xEE);
    D_88308960 = func_8004C990(0xEE, 0);
    func_8004C8C0(0x91);
    D_88308964 = func_8004C990(0x91, 0);
    func_88600270();
    func_8004C4B0(0x28);
    func_8004C4B0(0xD);
    func_8004C4B0(0xC);
    switch (D_8800686C) {
    case 3:
    case 4:
    case 5:
        D_88308934 = 5;
        break;
    default:
        D_88308934 = 4;
        break;
    }
    D_880068AC = func_8004D690(5);
    func_88005048();
    D_88308DF0 = ModelPreview_Create(D_80128C64, 0x64, 0x64);
    D_88308DE8 = ModelPreview_Create(D_80128C64, 0x108, 0xD2);
    *(u16 *)D_88308DF0 &= ~4;
    *(u16 *)D_88308DE8 &= ~4;
    *(u16 *)D_88308DF0 &= ~2;
    *(u16 *)D_88308DE8 &= ~2;
    *(u16 *)D_88308DE8 |= 1;
    D_886017AC = 0;
    if (arg0 == 0) {
        func_88306B24();
        func_88600C38(*D_88308DF8, 0);
    } else {
        func_88600CC8(*D_88308DF8);
    }
    func_80042D74(D_88308DF0, &func_886014D8);
    func_80042D74(D_88308DE8, &func_88005714);
    if (arg0 == 0) {
        func_80042FBC(D_88308DF0, (s32) *D_88308DF8);
        M2C_FIELD(M2C_FIELD(D_88308DF0, void **, 0x1C), s32 *, 0x4C) = 0;
    } else {
        func_80042FE4(D_88308DE8, *D_88308DF8);
        func_88600074(D_88308DE8);
        M2C_FIELD(M2C_FIELD(D_88308DE8, void **, 0x1C), s32 *, 0x4C) = 0;
    }
    M2C_FIELD(D_88308DF0, u16 *, 0) = (u16) (M2C_FIELD(D_88308DF0, u16 *, 0) & 0xFEFF);
    if (arg0 == 0) {
        D_88308930 = 0;
        for (i = 0; i != 5; i++) {
            sp58[i] = func_8004C874(0x28, i + 0xB);
        }
        M2C_FIELD(D_88601890, s16 *, 0x390) = func_88002958(&sp58, 5, 4, 1);
    } else {
        D_88308930 = 1;
        switch (arg0) {                             /* irregular */
        case 1:
            D_88308DFC = 1;
            break;
        case 2:
            D_88308DFC = 0;
            break;
        }
        D_88308DFD = func_883083C8(D_8860189C);
        D_88308DFE = func_88308464(D_8860189C);
        func_88004EB0();
    }
    D_88308DFA = *D_88308DF8;
    func_88307FB0(D_8860189C);
    func_88300AC4(arg0 == 0);
    D_88308DFF = 0;
    D_88308E00 = 0;
    D_88308E02 = 0;
    D_88308E05 = 0;
    D_88308E11 = 0;
    D_88308E12 = 0;
    D_88308E13 = 0;
    func_88000288(&D_88308E18, 0, 0xFF, 0, (s32) ((f32) 15 * func_80001FF0() / 60.0f + ((func_80001FF0() * (f32) 15 / 60.0f > 0.0f) ? 0.5f : -0.5f)), (s32) ((f32) 15 * func_80001FF0() / 60.0f + ((func_80001FF0() * (f32) 15 / 60.0f > 0.0f) ? 0.5f : -0.5f)), (s32) ((f32) 5 * func_80001FF0() / 60.0f + ((func_80001FF0() * (f32) 5 / 60.0f > 0.0f) ? 0.5f : -0.5f)), (s32) ((f32) 5 * func_80001FF0() / 60.0f + ((func_80001FF0() * (f32) 5 / 60.0f > 0.0f) ? 0.5f : -0.5f)));
    func_88307C2C();
    func_88305B84();
    main_pool_push_state(0x70617274);
    if (arg0 == 0) {
        func_88300304();
        return;
    }
    func_883002B8();
}

#ifndef M2C_FIELD /* sweep: m2c --valid-syntax helpers (mirrors mkdraft.py) */
#define M2C_UNK s32
#define M2C_UNK8 s8
#define M2C_UNK16 s16
#define M2C_UNK32 s32
#define M2C_UNK64 s64
#define M2C_FIELD(expr, type, offset) (*(type)((u8*)(expr) + (offset)))
#define M2C_BITWISE(type, expr) ((type)(expr))
#define M2C_ERROR(desc) 0
#define M2C_TRAP_IF(cond) ((void)0)
#define M2C_BREAK() ((void)0)
#define M2C_SYNC() ((void)0)
#define M2C_CARRY 0
#define M2C_STRUCT_COPY(dst, src) ((dst) = (src))
#endif

M2C_UNK Font_EnableLineBreak();                     /* extern */
M2C_UNK Gfx_FreeDisplayListBuffers();               /* extern */
M2C_UNK Gfx_InitDisplayListBuffers(M2C_UNK, M2C_UNK); /* extern */
/* PORT: Util_Free is declared in port_types.h */                             /* extern */
/* PORT: StageContext_Allocate is declared in port_types.h */ /* extern */
/* PORT: func_80008514 is declared in port_types.h */                         /* extern */
M2C_UNK func_80008574();                            /* extern */
M2C_UNK func_8002602C();                            /* extern */
s32 func_80047588(M2C_UNK, M2C_UNK);                /* extern */
M2C_UNK func_80047610();                            /* extern */
/* PORT: func_8004C09C is declared in port_types.h */                     /* extern */
M2C_UNK func_8004C398();                            /* extern */
void func_88304F5C(void);
void func_88305020(void);                            /* extern */
void func_883051E4(s32 arg0, s32 arg1);                    /* extern */
M2C_UNK main_pool_pop_state(M2C_UNK);               /* extern */
M2C_UNK main_pool_push_state(M2C_UNK);              /* extern */
extern s32 D_80128C60;
extern s32 D_88006860;
extern s32 D_8800687C;
extern s32 D_88601890;
extern s32 D_88601898;

s32 func_883059F0(s32 arg0, s32 arg1) {
    void *sp24; // PORT: a pointer (was 32-bit)
    s32 sp20;

    main_pool_push_state(0x424F4F4B);
    Gfx_InitDisplayListBuffers(0x14000, 0);
    sp24 = StageContext_Allocate(1, 0, 2, 0, 2, 1);
    func_8004C09C(7);
    D_8800687C = func_80047588(0x1C, 0);
    Font_EnableLineBreak();
    func_883051E4(arg0, arg1);
    func_80008514(sp24);
    func_88304E60();
    func_88304F5C();
    func_88305020();
    func_80008574();
    main_pool_pop_state(0x70617274);
    func_80047610();
    func_8004C398();
    Gfx_FreeDisplayListBuffers();
    if (D_88006860 == 7) {
        Util_Free(D_88601898);
        func_8002602C();
        Util_Free(D_88601890);
    }
    sp20 = (s32) *D_88308DF8;
    main_pool_pop_state(0x424F4F4B);
    D_80128C60 = D_88006860;
    return sp20;
}
#endif
