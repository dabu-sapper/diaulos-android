#include "global.h"
#include "fragment64_shared.h"
#include "geo.h"
#include "color_adjustment.h"
#include "fragment63.h"
#include "641E0.h"
#include "4CC20.h"
#include "3EA20.h"
#include "36300.h"
#include "3A00.h"
#include "3D630.h"
#include "3280.h"
#include "39C70.h"

// Prototypes of functions defined in other files (from their definitions; tools/add_prototypes.py)
s32 ModelAnim_HasCrossedFrame(void*, s16);
s32 ModelAnim_SetSpeed(u8 *arg0, s32 arg1); // PORT: as defined in src/3EA20.c



extern void func_80038E14(void *arg0, f32 arg1, f32 arg2, f32 arg3, f32 arg4, f32 arg5, f32 arg6, u16 arg7);// PORT: as defined in game/src/38A00.c
s32 func_87E136F0(s32 arg0, s32 arg1) {
    func_80038E14(arg1, (*(s32 *)((u8 *)(&D_87E1EC10) + (0))), (*(s32 *)((u8 *)(&D_87E1EC10) + (4))), (*(s32 *)((u8 *)(&D_87E1EC10) + (8))), (*(f32 *)((u8 *)(&D_87E1EC10) + (0xC))), (*(f32 *)((u8 *)(&D_87E1EC10) + (0x10))), (*(f32 *)((u8 *)(&D_87E1EC10) + (0x14))), 0);
    return 1;
}
void func_87E1374C(void) {
    s32 *state_ptr;
    s32 state;

    state_ptr = ((MinigameModelSlot *)D_87F119DC)->model.unk_000.unk_14;
    state = *state_ptr;
    switch (state) {
    case 1:
        ((MinigameModelSlot *)D_87F119DC)->unk_10.z -= 2.5f;
        ((MinigameModelSlot *)D_87F119DC)->model.unk_024.z += ((MinigameModelSlot *)D_87F119DC)->unk_10.z;
        if (((MinigameModelSlot *)D_87F119DC)->model.unk_024.z < 0.0f) {
            ((MinigameModelSlot *)D_87F119DC)->model.unk_024.z = 0.0f;
            ((MinigameModelSlot *)D_87F119DC)->unk_10.z *= -0.2f;
            return;
        }
        break;
    case 0:
        return;
    case 2:
        ((MinigameModelSlot *)D_87F119DC)->unk_10.y += 5.5f;
        ((MinigameModelSlot *)D_87F119DC)->model.unk_024.y += ((MinigameModelSlot *)D_87F119DC)->unk_10.y;
        if (((MinigameModelSlot *)D_87F119DC)->model.unk_024.y > 360.0f) {
            ((MinigameModelSlot *)D_87F119DC)->model.unk_000.unk_01 &= 0xFFFE;
            *state_ptr = 0;
        }
        break;
    }
}

// PORT: func_8004C990 is declared in port_types.h
// PORT: func_8004C990 is declared in port_types.h
extern u8 *func_8004CA60(u8 *);
extern void GeoRender_ApplyMaterialState(void);
void func_87E13848(s32 arg0, s32 arg1) {
    S1_unk_D_86002F58_004_000 *context;
    void *temp_v0;
    if (arg0 == 5) {
        context = D_8009491C;
        temp_v0 = context->unk_000.unk_14;
        gDPPipeSync(D_800D0510++);
        gDPSetCombine(D_800D0510++, 0xFFFFFF, 0xFFFCF238);
        gSPSegment(D_800D0510++, 0xF,
                   func_8004CA60((u8 *)func_8004C990(0x166, 0)));
        gSPDisplayList(D_800D0510++, *(void **)((u8 *)temp_v0 + 4));
        GeoRender_ApplyMaterialState();
    }
}

void func_87E13924(void *arg0, u8 *arg1) {
    f32 v;

    switch (*(s32 *)((u8 *)arg1 + 0x164)) {
    case 0:
    case 5:
        ((u8 *)arg0)[0x41] = 0;
        *(s32 *)((u8 *)arg0 + 0xC4) = 0xFF;
        break;
    case 1:
        v = *(f32 *)((u8 *)arg1 + 0x16C) - 0.3f;
        if (v < 0.0f) {
            v = 0.0f;
        }
        ((u8 *)arg0)[0x41] = 255.0f * v * 1.4285715f;
        *(s32 *)((u8 *)arg0 + 0xC4) = 0;
        ((u8 *)arg0)[0xC7] = (1.0f - *(f32 *)((u8 *)arg1 + 0x16C)) * 255.0f;
        break;
    case 2:
        ((u8 *)arg0)[0x41] = *(f32 *)((u8 *)arg1 + 0x16C) * 255.0f;
        *(s32 *)((u8 *)arg0 + 0xC4) = 0;
        break;
    case 3:
    case 4:
        v = (1.0f - *(f32 *)((u8 *)arg1 + 0x16C) * 2.5f) * 255.0f;
        if (v < 0.0f) {
            v = 0.0f;
        }
        ((u8 *)arg0)[0x41] = (v >= 0.0f) ? (s32)(v + 0.5f) : (s32)(v - 0.5f);
        *(s32 *)((u8 *)arg0 + 0xC4) = 0;
        ((u8 *)arg0)[0xC7] = *(f32 *)((u8 *)arg1 + 0x16C) * 255.0f;
        break;
    }
}

// PORT: func_87F025B8 is declared in port_types.h
// PORT: func_8003F1DC is declared in port_types.h
extern void func_8003F114(u8 *node, s16 animation, s16 model, void *data);// PORT: as defined in game/src/3FBE0.c
void *func_87E13C94(u8 *arg0) {
    u8 *obj;
    s32 *node;

    obj = func_87F025B8(arg0 + 4, func_87E1374C);
    if (obj != NULL) {
        node = (s32 *)(obj + 0x24);
        func_8003F1DC(node);
        func_8003F114(node, 0, -1, *(s32 *)(arg0 + 0x54));
        node = *(s32 **)(obj + 0x38);
        obj[0x25] &= 0xFFFE;
        node[0] = 0;
        node[1] = *(s32 *)(arg0 + 0x44);
    }
    return obj;
}

extern void GeoRender_ApplyMaterialState(void);
void func_87E13D18(s32 arg0, s32 arg1) {
    Func87E13D18Context *context;
    void *temp_v0;
    if (arg0 == 5) {
        context = (Func87E13D18Context *)D_8009491C;
        temp_v0 = *(void **)((u8 *)context + 0x14);
        gDPPipeSync(D_800D0510++);
        gSPClearGeometryMode(D_800D0510++, 0x400);
        gDPSetCombine(D_800D0510++, 0x42FFFF, -0x5C8);
        gDPSetEnvColor(D_800D0510++, context->red, context->green,
                       context->blue, context->alpha);
        gSPDisplayList(D_800D0510++, *(void **)((u8 *)temp_v0 + 4));
        GeoRender_ApplyMaterialState();
    }
}

extern void func_87E13924(void *, u8 *);
void func_87E13E04(void) {
    if (!(((MinigameModelSlot *)D_87F119DC)->flags & 0x10000000)) {
        func_87E13924(D_87F119DC, ((MinigameModelSlot *)D_87F119DC)->data);
    }
    ((MinigameModelSlot *)D_87F119DC)->model.unk_01E.x += func_8003570C() & 0xFFF;
    ((MinigameModelSlot *)D_87F119DC)->model.unk_01E.y += func_8003570C() & 0xFFF;
    ((MinigameModelSlot *)D_87F119DC)->model.unk_024.x += ((MinigameModelSlot *)D_87F119DC)->unk_10.x + ((MinigameModelSlot *)D_87F119DC)->unk_10.z * D_80087E50[(u16)((((MinigameModelSlot *)D_87F119DC)->frames % 360U) * 0x2FF) >> 4];
    ((MinigameModelSlot *)D_87F119DC)->model.unk_024.y += ((MinigameModelSlot *)D_87F119DC)->unk_10.y;
    if (((MinigameModelSlot *)D_87F119DC)->model.unk_024.y < -200.0f) {
        ((MinigameModelSlot *)D_87F119DC)->model.unk_024.y = 200.0f;
    }
    if (((MinigameModelSlot *)D_87F119DC)->model.unk_024.x > 200.0f) {
        ((MinigameModelSlot *)D_87F119DC)->model.unk_024.x += -400.0f;
    }
    if (((MinigameModelSlot *)D_87F119DC)->model.unk_024.x < -200.0f) {
        ((MinigameModelSlot *)D_87F119DC)->model.unk_024.x += 400.0f;
    }
}

/* mkdraft:func_87E13F84 begin */
// PORT: func_87F025B8 is declared in port_types.h
// PORT: func_8003F1DC is declared in port_types.h
extern void func_8003F114(u8 *node, s16 animation, s16 model, void *data);// PORT: as defined in game/src/3FBE0.c

void func_87E13F84(u8 *arg0, s32 arg1) {
    s32 i;
    u8 *item;
    s32 *node;
    f32 r;

    for (i = 0; i < 0x20; i++) {
        item = func_87F025B8((u8 *)arg0 + 4, func_87E13E04);
        if (item != NULL) {
            func_8003F1DC(item + 0x24);
            func_8003F114(item + 0x24, 0, -1, *(s32 *)((u8 *)arg0 + 0x58));
            *(s32 *)(item + 0xC) |= arg1;
            *(s32 *)(item + 0x1C) = func_8003570C() & 0xFFFF;
            *(s32 *)(item + 0x60) = D_87E1ADA8[i % 6];
            *(f32 *)(item + 0x48) = (f32)func_8003570C() / 4294967296.0f * 320.0f - 160.0f;
            *(f32 *)(item + 0x4C) = (f32)func_8003570C() / 4294967296.0f * 240.0f + 200.0f;
            r = (f32)func_8003570C() / 4294967296.0f * 0.05f + 0.15f;
            *(f32 *)(item + 0x5C) = r;
            *(f32 *)(item + 0x58) = r;
            *(f32 *)(item + 0x54) = r;
            *(f32 *)(item + 0x10) = ((f32)func_8003570C() / 4294967296.0f - 0.5f) * 2.0f;
            *(f32 *)(item + 0x18) = ((f32)func_8003570C() / 4294967296.0f - 0.5f) * 5.0f;
            *(f32 *)(item + 0x14) = -1.0f - (f32)func_8003570C() / 4294967296.0f;
            *(s32 *)(item + 0x20) = arg0;
            node = *(s32 **)(item + 0x38);
            node[0] = 0;
            node[1] = *(s32 *)((u8 *)arg0 + 0x48);
        }
    }
}
/* mkdraft:func_87E13F84 end */

/* mkdraft:func_87E1425C begin */

void func_87E1425C(u8 *arg0) {
    u8 *record;
    f32 amp;
    f32 step;
    f32 phase;
    f32 angle;
    s32 rounded;
    s32 i;

    if (*(s32 *)((u8 *)arg0 + 0x80) > 0) {
        switch (*(u32 *)((u8 *)arg0 + 0x164)) {
        case 0:
        case 1:
        case 2:
            amp = *(f32 *)((u8 *)arg0 + 0x16C) * 50.0f;
            break;
        case 3:
        case 4:
        case 5:
            amp = (1.0f - *(f32 *)((u8 *)arg0 + 0x16C)) * 50.0f;
            break;
        }
        step = 360.0f / (f32)*(s32 *)((u8 *)arg0 + 0x80);
        record = *(u8 **)((u8 *)arg0 + 0x6C);
        for (i = 0; i < *(s32 *)((u8 *)arg0 + 0x80); i++, record += 0x18C) {
            phase = *(f32 *)((u8 *)arg0 + 0x84) + step * (f32)i;
            angle = phase * 182.04167f;
            if (angle >= 0.0f) {
                rounded = (s32)(angle + 0.5f);
            } else {
                rounded = (s32)(angle - 0.5f);
            }
            *(f32 *)(record + 0x48) = D_80087E50[(u16)rounded >> 4] * amp * 2.5f;
            if (angle >= 0.0f) {
                rounded = (s32)(angle + 0.5f);
            } else {
                rounded = (s32)(angle - 0.5f);
            }
            *(f32 *)(record + 0x50) = D_80088E50[(u16)rounded >> 4] * amp * 2.5f;
            *(f32 *)(record + 0x4C) = 55.0f;
        }
        *(f32 *)((u8 *)arg0 + 0x84) += 2.0f;
        if (*(f32 *)((u8 *)arg0 + 0x84) > 360) {
            *(f32 *)((u8 *)arg0 + 0x84) -= 360.0f;
        }
    }
}
/* mkdraft:func_87E1425C end */

extern void func_87E13924(void *, u8 *);

void func_87E14458(void) {
    func_87E13924(D_87F119DC, (((MinigameModelSlot *)D_87F119DC)->data));
}

extern ColorAdjustment func_8003F5AC(u8 *);
// PORT: func_80041FA0 is declared in port_types.h
// PORT: func_80041FD0 is declared in port_types.h
// PORT: func_800428F8 is declared in port_types.h
// PORT: ModelAnim_SetResourceAnimation is declared in port_types.h
// PORT: ModelAnim_SetEventTrack is declared in port_types.h
extern void func_8003F114(u8 *node, s16 animation, s16 model, void *data);// PORT: as defined in game/src/3FBE0.c
void func_87E14480(u8 *resource, Fragment63MonSlot *slot, u8 *model, s32 arg3, s32 arg4) {
    u8 *mon = slot->mon + 4;
    u16 species;

    if (mon == NULL) {
        return;
    }
    if (*(s8 *)slot->mon == 0) {
        func_80041FA0(resource, Pokemon_GetDisplaySpecies(mon), (Func80041FA0State){ .word = slot->adjustment.raw }); // PORT: the same word
    } else {
        species = Pokemon_GetDisplaySpecies(mon);
        func_80041FD0(resource, species, (Func80041FA0State){ .word = func_8003F5AC(mon).raw }, func_8006456C(*(u16 *)(mon + 0x16))); // PORT: the same word
    }
    func_800428F8(resource);
    func_8003F114(model, 0, 0, **(s32 **)(*(u8 **)(resource + 0x38) + 8));
    ModelAnim_SetResourceAnimation(resource, model, arg3);
    ModelAnim_SetEventTrack(model, arg4);
    model[0x1D] = 0;
}

s32 func_87E14578(u8 *arg0, s32 *arg1, s32 *arg2) {
    u8 *base;
    u8 *entry;
    s32 old;
    s32 index;
    s32 i;

    *(u8 **)(arg0 + 0xC) = NULL;
    base = *(u8 **)(arg0 + 4);
    old = *(s32 *)(arg0 + 8);
    do {
        *(s32 *)(arg0 + 8) += 1;
        index = *(s32 *)(arg0 + 8);
        // FAKE: the empty statement has no run-time effect. Its compare is the first use
        // of 0x12 in the loop body, which makes IDO materialize 0x12 in $t1 ahead of the
        // loop; without it the diff score is 79/89 (prologue, loop compare and epilogue).
        if (index == 0x12) { }
        if (index >= 0x12) {
            *(s32 *)(arg0 + 8) = 0;
            index = 0;
        }
        i = 0;
        entry = (u8 *)((u32 (*)[3])(base + 0x88))[index] - 0x88;
        for (; i < 0x12; i++) {
            if (*(u8 **)(entry + 0x88) != NULL) {
                if ((((u32)*(s32 *)(entry + 0x90) << 1) >> 31) != 0) {
                    if (*(s32 *)((u8 *)D_87E1ADC0 + i * 0x34) == *(u8 *)(*(u8 **)(entry + 0x88) + 4)) {
                        *(u8 **)(arg0 + 0xC) = (u8 *)D_87E1ADC0[i];
                        break;
                    }
                }
            } else {
                *(u8 **)(arg0 + 0xC) = NULL;
                break;
            }
        }
    } while (*(u8 **)(arg0 + 0xC) == NULL);
    if (*(u8 **)(arg0 + 0xC) == NULL) {
        *(u8 **)(arg0 + 0xC) = (u8 *)D_87E1ADC0;
        *arg1 = *(s32 *)((u8 *)D_87E1ADC0 + 4);
        *arg2 = *(s32 *)(*(u8 **)(arg0 + 0xC) + 8);
    } else if (*(u32 *)((u8 *)((u32 (*)[3])(base + 0x90))[*(s32 *)(arg0 + 8)]) >> 31) {
        *arg1 = *(s32 *)(*(u8 **)(arg0 + 0xC) + 0x10);
        *arg2 = *(s32 *)(*(u8 **)(arg0 + 0xC) + 0x14);
    } else {
        *arg1 = *(s32 *)(*(u8 **)(arg0 + 0xC) + 4);
        *arg2 = *(s32 *)(*(u8 **)(arg0 + 0xC) + 8);
    }
    return old != *(s32 *)(arg0 + 8);
}

/* mkdraft:func_87E146DC begin */
extern s32 func_87E14578();
extern void func_87F0C358(void *, s32, f32, f32, f32, f32, f32, f32);

s32 func_87E146DC(void *arg0, u8 *arg1, s32 arg2) {
    s32 result = 0;
    s32 out0;
    s32 out1;

    if (func_87E14578((void *)arg1, &out0, &out1) != 0 || arg2 != 0) {
        func_8003F1DC((u8 *)arg0 + 0x24);
        func_87E14480(*(u8 **)arg1,
                      (Fragment63MonSlot *)((*(s32 *)(arg1 + 8) * 12 +
                                             *(s32 *)(arg1 + 4)) + 0x88),
                      (u8 *)arg0 + 0x24, out0, out1);
        *(f32 *)((u8 *)arg0 + 0x54) = *(f32 *)((u8 *)arg0 + 0x58) =
            *(f32 *)((u8 *)arg0 + 0x5C) = *(f32 *)(*(u8 **)(arg1 + 0xC) + 0x1C);
        *(Unk6 *)((u8 *)arg0 + 0x42) = *(Unk6 *)(*(u8 **)(arg1 + 0xC) + 0x20);
        *(Unk12 *)((u8 *)arg0 + 0x48) = *(Unk12 *)(*(u8 **)(arg1 + 0xC) + 0x28);
        func_87F0C358(&D_87E1EC10, 0xAA,
                      *(f32 *)((u8 *)&D_87E1EC10 + 0xC),
                      *(f32 *)((u8 *)&D_87E1EC10 + 0x10),
                      *(f32 *)((u8 *)&D_87E1EC10 + 0x14),
                      D_87E1B168[*(s32 *)(arg1 + 8)],
                      (((f32)func_8003570C() / 4294967296.0f) * 20.0f) * -1.0f -
                          5.0f,
                      (((f32)func_8003570C() / 4294967296.0f) * 60.0f) - 30.0f);
        result = 1;
    }
    return result;
}
void func_87E14898(void *arg0) {
    s32 anim;
    u8 *entry;

    if (ModelAnim_IsFinished((u8 *)&((MinigameModelSlot *)D_87F119DC)->model.unk_000.unk_00) != 0) {
        if ((((u32 (*)[3])(*(u8 **)((u8 *)arg0 + 4) + 0x90))[*(s32 *)((u8 *)arg0 + 8)][0] >> 31) != 0) {
            entry = *(u8 **)((u8 *)arg0 + 0xC);
            anim = *(s32 *)(entry + 4);
            if (anim == ((MinigameModelSlot *)D_87F119DC)->model.unk_040.unk_00) {
                ModelAnim_SetResourceAnimation(*(s32 *)arg0, ((u8 *)&((MinigameModelSlot *)D_87F119DC)->model.unk_000.unk_00), *(s32 *)(entry + 0x10));
                ModelAnim_SetEventTrack(((u8 *)&((MinigameModelSlot *)D_87F119DC)->model.unk_000.unk_00), -1);
                ModelAnim_SetEventTrack(((u8 *)&((MinigameModelSlot *)D_87F119DC)->model.unk_000.unk_00), *(s32 *)(*(u8 **)((u8 *)arg0 + 0xC) + 0x14));
                return;
            }
            ModelAnim_SetResourceAnimation(*(s32 *)arg0, ((u8 *)&((MinigameModelSlot *)D_87F119DC)->model.unk_000.unk_00), anim);
            return;
        }
        ModelAnim_SetFrame(((u8 *)&((MinigameModelSlot *)D_87F119DC)->model.unk_000.unk_00), 0);
    }
}

// PORT: ModelAnim_SetEventTrack is declared in port_types.h
void func_87E14984(void *arg0) {
    s32 sp1C;
    s32 sp18;
    void *temp_v0;
    u8 *global;

    global = (u8 *)D_87F119DC;
    temp_v0 = *(void **)((u8 *)arg0 + 0xC);
    if (*(s32 *)((u8 *)temp_v0 + 4) == *(s16 *)(global + 0x64)) {
        sp1C = *(s32 *)((u8 *)temp_v0 + 0xC);
        sp18 = *(s32 *)((u8 *)temp_v0 + 8);
    } else {
        sp1C = *(s32 *)((u8 *)temp_v0 + 0x18);
        sp18 = *(s32 *)((u8 *)temp_v0 + 0x14);
    }
    if (ModelAnim_IsEventTrackDone(global + 0x24) != 0) {
        if (sp1C != 0) {
            if ((func_8003570C() % 31U) < 2U) {
                ModelAnim_SetEventTrack(((u8 *)&((MinigameModelSlot *)D_87F119DC)->model.unk_000.unk_00), -1);
                ModelAnim_SetEventTrack(((u8 *)&((MinigameModelSlot *)D_87F119DC)->model.unk_000.unk_00), sp18);
            }
        } else {
            ModelAnim_SetEventTrack(((u8 *)&((MinigameModelSlot *)D_87F119DC)->model.unk_000.unk_00), -1);
            ModelAnim_SetEventTrack(((u8 *)&((MinigameModelSlot *)D_87F119DC)->model.unk_000.unk_00), sp18);
        }
    }
}

/* mkdraft:func_87E14A60 begin */
extern s32 func_87E146DC(void *, u8 *, s32);


void func_87E14A60(void) {
    void *ptr;
    void *sub;
    ptr = *((void **) &((MinigameModelSlot *)D_87F119DC)->dataIndex);
    // FAKE: the zero product keeps the child pointer, loaded from ptr + 4, in $a1 for
    // the 0x164 test; comparing against a plain 0 loads it into $v0 instead and copies
    // it with an extra move (diff score 340). The product is zero for every pointer.
    if ((*((s32 *) (((u8 *) (*((void **) (((u8 *) ptr) + 4)))) + 0x164))) == (((s32) (*((void **) (((u8 *) ptr) + 4)))) * 0)) {
        if (!((*((s32 *) &((MinigameModelSlot *)D_87F119DC)->flags)) & 0x10000000)) {
            func_87E146DC(((u8 *) D_87F119DC), (s32) ptr, 1);
            sub = *((void **) (((u8 *) (*((void **) (((u8 *) ptr) + 4)))) + 0x40));
            if (sub != NULL) {
                *((f32 *) &((MinigameModelSlot *)D_87F119DC)->model.unk_024.x) += *(((f32 *) sub) + 0x34);
                *((f32 *) &((MinigameModelSlot *)D_87F119DC)->model.unk_024.y) += *((f32 *) (((u8 *) (*((void **) (((u8 *) (*((void **) (((u8 *) ptr) + 4)))) + 0x40)))) + 0xD4));
                *((f32 *) &((MinigameModelSlot *)D_87F119DC)->model.unk_024.z) += *((f32 *) (((u8 *) (*((void **) (((u8 *) (*((void **) (((u8 *) ptr) + 4)))) + 0x40)))) + 0xD8));
            }
            *((u32 *) &((MinigameModelSlot *)D_87F119DC)->flags) |= 0x10000000;
        }
    } else {
        *((u32 *) &((MinigameModelSlot *)D_87F119DC)->flags) &= ~0x10000000;
    }
    func_87E13924(((u8 *) D_87F119DC), (s32) (*((void **) (((u8 *) ptr) + 4))));
    if ((*((u8 *) &((MinigameModelSlot *)D_87F119DC)->model.materialAlpha)) == 0) {
        *((u8 *) &((MinigameModelSlot *)D_87F119DC)->model.unk_000.unk_01) = (*((u8 *) &((MinigameModelSlot *)D_87F119DC)->model.unk_000.unk_01) & 0xFFFE);
    } else {
        *((u8 *) &((MinigameModelSlot *)D_87F119DC)->model.unk_000.unk_01) |= 1;
    }
    func_87E14898(ptr);
    func_87E14984(ptr);
}
void func_87E14BA8(void) {
extern s32 ModelAnim_SetAnimation(S1_unk_D_86002F58_004_000 *object, s32 animation); // PORT: as defined in src/3FBE0.c
    s32 state;
    u8 *ctx;
    void *ptr;
    f32 value;
    ctx = D_87F119DC;
    ptr = *((void **) (ctx + 0x20));
    do { state = *((s32 *) (((u8 *) (*((void **) ptr))) + 0x164)); } while (0);
    switch (state) {
    case 1:
    case 2:
        if ((*((s32 *) &((MinigameModelSlot *)D_87F119DC)->flags)) & 0x10000000) {
            ModelAnim_SetSpeed(((u8 *)&((MinigameModelSlot *)D_87F119DC)->model.unk_000.unk_00), 0x10000);
            ModelAnim_SetFrame(((u8 *)&((MinigameModelSlot *)D_87F119DC)->model.unk_000.unk_00), 0);
            *((u32 *) &((MinigameModelSlot *)D_87F119DC)->flags) &= ~0x10000000;
        }
        if (ModelAnim_HasCrossedFrame(((u8 *)&((MinigameModelSlot *)D_87F119DC)->model.unk_000.unk_00), 30)) {
            ModelAnim_SetSpeed(((u8 *)&((MinigameModelSlot *)D_87F119DC)->model.unk_000.unk_00), 0);
        }
        break;
    case 3:
        ModelAnim_SetSpeed(((u8 *)&((MinigameModelSlot *)D_87F119DC)->model.unk_000.unk_00), 0x10000);
        if (ModelAnim_IsFinished((u8 *)&((MinigameModelSlot *)D_87F119DC)->model.unk_000.unk_00)) {
            ModelAnim_SetAnimation(((u8 *)&((MinigameModelSlot *)D_87F119DC)->model.unk_000.unk_00), -1);
            ModelAnim_SetAnimation(((u8 *)&((MinigameModelSlot *)D_87F119DC)->model.unk_000.unk_00), 0);
            ModelAnim_SetSpeed(((u8 *)&((MinigameModelSlot *)D_87F119DC)->model.unk_000.unk_00), 0);
            *((u32 *) &((MinigameModelSlot *)D_87F119DC)->flags) |= 0x10000000;
        }
        break;
    case 4:
        ModelAnim_SetSpeed(((u8 *)&((MinigameModelSlot *)D_87F119DC)->model.unk_000.unk_00), 0x30000);
        if (ModelAnim_IsFinished((u8 *)&((MinigameModelSlot *)D_87F119DC)->model.unk_000.unk_00)) {
            *((f32 *) &((MinigameModelSlot *)D_87F119DC)->model.unk_030.z) = 0.0f;
            value = *((f32 *) &((MinigameModelSlot *)D_87F119DC)->model.unk_030.z);
            *((f32 *) &((MinigameModelSlot *)D_87F119DC)->model.unk_030.y) = value;
            *((f32 *) &((MinigameModelSlot *)D_87F119DC)->model.unk_030.x) = value;
        }
        break;
    }
}

void func_87E14D24(void) {
    s32 rounded;
    f32 ratio;
    f32 scaled;
    s32 *child; // FAKE: single-use copy of the pointer at +0x20; diff score 75 without it.

    child = ((MinigameModelSlot *)D_87F119DC)->data;
    func_87E13924(D_87F119DC, *child);
    *(u8 *)&((MinigameModelSlot *)D_87F119DC)->model.materialAlpha = 0xFF;
    ratio = *(u8 *)&((MinigameModelSlot *)D_87F119DC)->model.unk_0A0.a / 255.0f;
    scaled = (1.0f - ratio) * 220.0f;
    if (scaled >= 0.0f) {
        rounded = scaled + 0.5f;
    } else {
        rounded = scaled - 0.5f;
    }
    *(u8 *)&((MinigameModelSlot *)D_87F119DC)->model.unk_0A0.a = 220 - rounded;
}

void func_87E14E08(u8 *arg0) {
    s32 duration;
    s32 next;

    (*(s32 *)(arg0 + 0x160))++;
    switch (*(s32 *)(arg0 + 0x164)) {
    case 0:
        duration = 15;
        next = 1;
        break;
    case 1:
        duration = 20;
        next = 2;
        break;
    case 2:
        duration = 150;
        next = 3;
        break;
    case 3:
        duration = 30;
        next = 0;
        break;
    case 4:
        duration = 10;
        next = 5;
        break;
    case 5:
        duration = 1;
        next = 5;
        break;
    }
    if (*(s32 *)(arg0 + 0x164) == 4) {
        if (duration < *(s32 *)(arg0 + 0x160)) {
            *(s32 *)(arg0 + 0x160) = duration;
            *(s32 *)(arg0 + 0x164) = next;
        }
    } else {
        if (*(s32 *)(arg0 + 0x164) == 2 && *(s32 *)(arg0 + 0x168) != -1) {
            *(s32 *)(arg0 + 0x160) = 0;
            *(s32 *)(arg0 + 0x164) = *(s32 *)(arg0 + 0x168);
            *(s32 *)(arg0 + 0x168) = -1;
        }
        if (duration < *(s32 *)(arg0 + 0x160)) {
            *(s32 *)(arg0 + 0x160) = 0;
            if (*(s32 *)(arg0 + 0x168) != -1) {
                *(s32 *)(arg0 + 0x164) = *(s32 *)(arg0 + 0x168);
                *(s32 *)(arg0 + 0x168) = -1;
            } else {
                *(s32 *)(arg0 + 0x164) = next;
            }
        }
    }
    switch (*(s32 *)(arg0 + 0x164)) {
    case 2:
        *(f32 *)(arg0 + 0x16C) = 1.0f;
        break;
    case 0:
    case 5:
        *(f32 *)(arg0 + 0x16C) = 0.0f;
        break;
    default:
        *(f32 *)(arg0 + 0x16C) = (f32)*(s32 *)(arg0 + 0x160) / duration;
        break;
    }
}

extern void func_87E120F8(void *arg0);// PORT: as defined in game/src/fragments/minigame_select/fragment63_312AE0.c
extern void func_87E1425C(u8 *);
/* PORT: func_87F0277C is declared in port_types.h */// PORT: as defined in game/src/fragments/minigame_shared_library/fragment64_324FB0.c
extern void func_87F0C3EC(s32 *);
void func_87E14F98(u8 *arg0) {
    func_87E14E08((u8 *)arg0);
    func_87F0277C(arg0 + 4);
    func_87F0277C(arg0 + 0x18);
    func_87F0277C(arg0 + 0x2C);
    func_87E1425C(arg0);
    func_87E120F8(arg0 + 0x64);
    func_87F0C3EC(&D_87E1EC10);
}

extern void func_87F0C094(void *, f32, f32, f32, f32, s32, s32);
// PORT: main_pool_get_available is declared in main_pool.h
// PORT: MainPool_AllocState is declared in main_pool.h
extern void *process_geo_layout(S1_MemoryBlock *pool, void *script);// PORT: as defined in game/src/40600.c
// PORT: MainPool_FinalizeAllocation is declared in main_pool.h
extern void *GeoNode_CreateContainer(void *, void *); // PORT: void * where the definition takes a pointer
extern void PokeIcon_InitResourceArchives(void);
extern void func_87E11E48(void *, u8 *, s32);
// PORT: MainPool_AllocAligned is declared in main_pool.h
extern Gfx *func_87F08E3C(void *arg0, s32 arg1);// PORT: as defined in game/src/fragments/minigame_shared_library/fragment64_32AEF0.c
// PORT: func_87F0252C is declared in port_types.h
extern void *PokeIcon_AllocLoadContext(s32); // PORT: void * where the definition takes a pointer
void func_87E14FF4(u8 *arg0, s32 arg1) {
    Unk87E14FF4D *dd;
    Unk87E14FF4E *e;
    u8 **f;
    Unk87E14FF4Elem *a;
    Unk87E14FF4Elem *b;
    Unk87E14FF4Elem *c;
    s32 i;
    s32 pool;

    *(s32 *)arg0 = arg1;
    *(s32 *)(arg0 + 0x160) = 0;
    *(s32 *)(arg0 + 0x164) = 0;
    *(s32 *)(arg0 + 0x168) = -1;
    *(s32 *)(arg0 + 0x40) = 0;
    *(f32 *)(arg0 + 0x16C) = 0.0f;
    func_87F0C094(&D_87E1EC10, 0.0f, 45.0f, 0.0f, 900.0f, -0x11C7, 0);
    pool = MainPool_AllocState(main_pool_get_available(), 0);
    *(s32 *)(arg0 + 0x170) = process_geo_layout(pool, D_87E1B1B0);
    MainPool_FinalizeAllocation(pool);
    GeoNode_CreateContainer(0, D_87E1EBE0);
    GeoNode_CreateContainer(0, D_87E1EBF8);
    for (i = 0; i < 0x12; i++) {
        *(s32 *)(arg0 + i * 0xC + 0x88) = 0;
        *(u8 *)(arg0 + i * 0xC + 0x90) &= 0xFF7F;
    }
    PokeIcon_InitResourceArchives();
    func_8004DDF4(0xDC);
    func_8004DDF4(0xDD);
    func_87E11E48(D_87E1EBE0, arg0 + 0x64, 9);
    *(s32 *)(arg0 + 0x80) = 0;
    *(f32 *)(arg0 + 0x84) = 0.0f;
    func_8004C8C0(0x166);
    pool = MainPool_AllocState(main_pool_get_available(), 0);
    a = (Unk87E14FF4Elem *)MainPool_AllocAligned(pool, 0x330C, 4);
    b = (Unk87E14FF4Elem *)MainPool_AllocAligned(pool, 0x18C, 4);
    c = (Unk87E14FF4Elem *)MainPool_AllocAligned(pool, 0x318, 4);
    *(s32 *)(arg0 + 0x54) = process_geo_layout(pool, D_87E1ACE0);
    *(s32 *)(arg0 + 0x58) = process_geo_layout(pool, D_87E1AD14);
    *(s32 *)(arg0 + 0x5C) = WidgetTree_RunMessagePanelSilent(pool, 0xDC);
    *(s32 *)(arg0 + 0x60) = WidgetTree_RunMessagePanelSilent(pool, 0xDD);
    dd = (Unk87E14FF4D *)MainPool_AllocAligned(pool, 0x108, 4);
    e = (Unk87E14FF4E *)MainPool_AllocAligned(pool, 0x10, 4);
    f = (u8 **)MainPool_AllocAligned(pool, 4, 4);
    MainPool_FinalizeAllocation(pool);
    *(s32 *)(arg0 + 0x44) = func_87F08E3C(func_8004C990(0x166, 0), 0x0F000000);
    *(u8 **)(arg0 + 0x48) = D_87E1AD88;
    func_87F0252C(D_87E1EBF8, arg0 + 4, (u8 *)a, 0x21);
    func_87F0252C(D_87E1EBE0, arg0 + 0x18, (u8 *)b, 1);
    func_87F0252C(D_87E1EBE0, arg0 + 0x2C, (u8 *)c, 2);
    for (i = 0; i < 0x21; i++) {
        a[i].unk38 = (u8 *)&dd[i];
    }
    for (i = 0; i < 1; i++) {
        b[i].unk20 = (u8 *)&e[i];
        e[i].id = PokeIcon_AllocLoadContext(5);
        e[i].owner = arg0;
        e[i].unk8 = 0;
    }
    for (i = 0; i < 2; i++) {
        c[i].unk20 = (u8 *)&f[i];
        f[i] = arg0;
    }
}

void func_87E15324(u8 *arg0) {}

void func_87E1532C(u8 *arg0) {}

extern s32 ModelAnim_SetAnimation(S1_unk_D_86002F58_004_000 *object, s32 animation); // PORT: as defined in src/3FBE0.c
// PORT: func_87F025B8 is declared in port_types.h
void func_87E15334(u8 *arg0)
{
    F15334StackChild *child;
    u8 *pool[2];
    f32 scale;
     do {         pool[0] = arg0 + 0x2C;         child = func_87F025B8(pool[0], func_87E14D24);         if (child != 0) {             func_8003F1DC(child->anim);             func_8003F114(child->anim, 0, -1, *(s32 *)(arg0 + 0x60));             scale = 0.15f;             child->scale[0] = scale;             child->scale[1] = scale;             child->scale[2] = scale;             child->opacity = 0xFF;             *(F15334StackChild **)(arg0 + 0x40) = child;         }         child = func_87F025B8(pool[0], func_87E14BA8);         if (child != 0) {             func_8003F1DC(child->anim);             func_8003F114(child->anim, 0, -1, *(s32 *)(arg0 + 0x5C));             ModelAnim_SetAnimation(child->anim, 0);             scale = 0.32f;             child->scale[2] = scale;             child->scale[1] = scale;             child->scale[0] = scale;             child->height = 5.0f;             child->alpha = 0xC8;         }     } while (0);
}

// PORT: func_87F025B8 is declared in port_types.h
extern s32 func_87E146DC(void *, u8 *, s32);
void func_87E15430(void *arg0) {
    void *result;
    result = func_87F025B8((u8 *)arg0 + 0x18, (void *)func_87E14A60);
    if (result != NULL) {
        func_87E146DC(result, *(s32 *)((u8 *)result + 0x20), 1);
        *(u8 *)((u8 *)result + 0x41) = 0;
    }
}

void func_87E15478(u8 *arg0) {
    s32 temp_v1;
    u8 *var_v0;

    if ((var_v0 = func_87E13C94(arg0)) != NULL) {
        temp_v1 = *(s32 *)(var_v0 + 0x38);
        *(s32 *)temp_v1 = 1;
        var_v0[0x25] |= 1;
        *(f32 *)(var_v0 + 0x10) = 0.0f;
        *(f32 *)(var_v0 + 0x14) = 0.0f;
        // FAKE: spelling this zero 0.f keeps it out of the shared $f0 zero;
        // diff score 215 with 0.0f.
        *(f32 *)(var_v0 + 0x48) = 0.f;
        *(f32 *)(var_v0 + 0x18) = 0.0f;
        *(f32 *)(var_v0 + 0x4C) = 30.0f;
        *(f32 *)(var_v0 + 0x50) = 500.0f;
    }
}

extern void func_87E13F84(u8 *, s32);
void func_87E154E4(s32 arg0) {
    func_87E13F84(arg0, 0x10000000);
}

extern void *func_87E12070(void *, s32, s32);
void func_87E15504(u8 *arg0, s32 arg1) {
    u8 *context = *(u8 **)(arg0 + 0xC);
    s32 *resource = *(s32 **)(context + 0x38);
    s32 i;
    u8 *entry;

    *resource = 2;
    *(f32 *)(context + 0x10) = 0.0f;
    *(f32 *)(context + 0x14) = 0.0f;
    context[0x25] |= 1;
    *(f32 *)(context + 0x18) = 0.0f;
    *(s32 *)(arg0 + 0x80) = arg1;
    *(f32 *)(arg0 + 0x84) = 0.0f;
    for (i = 0; i < *(s32 *)(arg0 + 0x80); i++) {
        entry = func_87E12070(arg0 + 0x64, (s32)func_87E14458, i);
        if (entry != NULL) {
            *(u8 **)(entry + 0x20) = arg0;
            entry[0x41] = 0;
        }
    }
    func_87E15334(arg0);
    func_87E15430(arg0);
    func_87E13F84((s32)arg0, 0);
    *(s32 *)(arg0 + 0x160) = 0;
    *(s32 *)(arg0 + 0x164) = 0;
}

void func_87E155DC(u8 *arg0) {
    *(s32 *)(arg0 + 0x168) = 4;
}

extern void func_87F0ACDC(void *, s32, void *, s32);
void func_87E155E8(F155E8I7Owner *arg0, s32 arg1, s32 arg2, f32 arg3, s32 arg4, s32 arg5) {
    arg0->records[arg2].color = *(u32 *)&arg3;
    func_87F0ACDC(&arg0->records[arg2].data, arg2, arg0->head, arg1);
    arg0->records[arg2].flags.high = arg4;
    arg0->records[arg2].flags.next = arg5;
}

extern void Geo_RenderRootNode(u8 *node);// PORT: as defined in game/src/39C70.c
void WidgetTree_OpenMessagePanel_fragment63(u8 *arg0) {
    Geo_RenderRootNode(*(s32 *)(arg0 + 0x170));
}

s32 func_87E15698(u8 *arg0) {
    return *(s32 *)(arg0 + 0x164);
}
