#include "global.h"
#include "fragment64.h"
#include "3280.h"
#include "3A00.h"
#include "4CC20.h"
#include "fragment64.h"
#include "geo.h"


extern void GraphNode_RemoveChild(F2340State *, F2340Node *);
void func_87F02340(F2340State *arg0) {
    F2340Node *node;
    node = arg0->child;
    while (node) {
        GraphNode_RemoveChild(arg0, node);
        node = arg0->child;
    }
}

// PORT: func_87F026E8 is declared in port_types.h




void func_87F02388(void *arg0) {
    func_87F023B0(D_80126420, arg0);
}

void func_87F023B0(void *arg0, F2684State *arg1) {
    MinigameModelSlot *item; // PORT: typed slots (0x18C bytes on the N64)
    s32 i;

    item = arg1->items;
    i = 0;
    while (i < arg1->count) {
        func_87F026E8(arg1, item);
        GraphNode_RemoveChild(arg0, (F2340Node *)&item->model);
        i += 1;
        item++;
    }
}

void func_87F0242C(void *arg0) {
    *(s16 *)((u8 *)arg0 + 0x22) = 0;
    *(s16 *)((u8 *)arg0 + 0x20) = *(s16 *)((u8 *)arg0 + 0x22);
    *(s16 *)((u8 *)arg0 + 0x1E) = *(s16 *)((u8 *)arg0 + 0x22);
    *(f32 *)((u8 *)arg0 + 0x2C) = 1.0f;
    *(f32 *)((u8 *)arg0 + 0x28) = 1.0f;
    *(f32 *)((u8 *)arg0 + 0x24) = 1.0f;
    *(s16 *)((u8 *)arg0 + 0x18) = 0;
    *(s16 *)((u8 *)arg0 + 0x1A) = 0;
    ((u8 *)arg0)[0x1D] = 0xFF;
    ((u8 *)arg0)[0x1C] = 0;
    *(s32 *)((u8 *)arg0 + 0xA0) = -0x100;
    *(s32 *)((u8 *)arg0 + 0x3C) = -0x100;
    *(s16 *)((u8 *)arg0 + 0x40) = 0;
    *(s32 *)((u8 *)arg0 + 0x44) = 0;
    *(s32 *)((u8 *)arg0 + 0x48) = 0;
    *(s32 *)((u8 *)arg0 + 0x4C) = 0x10000;
    *(s16 *)((u8 *)arg0 + 0x52) = 0;
    *(s16 *)((u8 *)arg0 + 0x54) = 0;
    *(s32 *)((u8 *)arg0 + 0x58) = 0;
    *(s16 *)((u8 *)arg0 + 0x5C) = 0;
    // karodo: always-true block around the second group; without it IDO drops the first +0x1E/+0x20 stores.
    if (1) {
        *(s16 *)((u8 *)arg0 + 0x5E) = 0;
        ((u8 *)arg0)[2] = 0;
        ((u8 *)arg0)[3] = 0;
        *(f32 *)((u8 *)arg0 + 0x38) = 1.0f;
        *(f32 *)((u8 *)arg0 + 0x34) = 1.0f;
        *(f32 *)((u8 *)arg0 + 0x30) = 1.0f;
        *(f32 *)((u8 *)arg0 + 0x24) = 0.0f;
        *(f32 *)((u8 *)arg0 + 0x28) = 0.0f;
        *(f32 *)((u8 *)arg0 + 0x2C) = 0.0f;
    }
    *(s16 *)((u8 *)arg0 + 0x20) = *(s16 *)((u8 *)arg0 + 0x22);
    *(s16 *)((u8 *)arg0 + 0x1E) = *(s16 *)((u8 *)arg0 + 0x22);
}

extern void GeoNode_CreateContainer(void *, void *); // PORT: void * where the definition takes a pointer
void func_87F024CC(void) {
    GeoNode_CreateContainer(0, &D_87F119C0);
}

void func_87F024F4(F2684State *arg0, MinigameModelSlot *arg1, s32 arg2) {
    func_87F0252C(D_80126420, arg0, arg1, arg2);
}

// PORT: func_8003F03C is declared in port_types.h
// PORT: arg2 is an array of arg3 host slots (sizeof(MinigameModelSlot) each; 0x18C on the N64)
void func_87F0252C(void *arg0, F2684State *arg1, MinigameModelSlot *arg2, s32 arg3) {
    s32 i;

    arg1->count = arg3;
    arg1->used = 0;
    arg1->items = arg2;
    arg1->head = NULL;
    arg1->tail = NULL;
    for (i = 0; i < arg1->count; i++) {
        arg2->flags = 0;
        arg2->prev = NULL;
        arg2->next = NULL;
        func_8003F03C(&arg2->model, arg0);
        arg2++;
    }
}

/* mkdraft:func_87F025B8 begin */

// Takes a free slot of the pool, gives it the update callback arg1 and appends it to the in-use list.
// PORT: typed (the slot's callback and links were stored as 32-bit words)
MinigameModelSlot *func_87F025B8(F2684State *arg0, void (*arg1)(void)) {
    MinigameModelSlot *var_v1;
    MinigameModelSlot *var_v0;

    var_v1 = NULL;
    if (arg0->used < arg0->count) {
        var_v0 = arg0->items;
        do {
            if (var_v0->flags == 0) {
                var_v1 = var_v0;
            } else {
                var_v0++;
            }
        } while (var_v1 == NULL);
        var_v1->flags = 1;
        var_v1->update = arg1;
        var_v1->frames = 0;
        var_v1->unk_10.z = 0.0f;
        var_v1->unk_10.y = 0.0f;
        var_v1->unk_10.x = 0.0f;
        func_87F0242C(&var_v1->model);
        arg0->used += 1;
        var_v1->prev = arg0->tail;
        var_v1->next = NULL;
        if (arg0->head == NULL) {
            arg0->head = var_v1;
        }
        if (arg0->tail != NULL) {
            arg0->tail->next = var_v1;
        }
        arg0->tail = var_v1;
    }
    return var_v1;
}
/* mkdraft:func_87F025B8 end */


void func_87F02684(F2684State *arg0) {
    MinigameModelSlot *item;
    s32 i;
    item = arg0->items;
    i = 0;
    while (i < arg0->count) {
        func_87F026E8(arg0, item);
        i += 1;
        item++;
    }
}

// PORT: func_8003F1DC is declared in port_types.h
// Releases an active 0x18C-byte item: clears its active flag (+0xC) and unlinks
// it from the state's active list (head +0xC, tail +0x10, count +4), the inverse
// of the append in func_87F025B8. Items link through prev (+0) and next (+4).
void func_87F026E8(F2684State *state, MinigameModelSlot *item) { // PORT: typed
    if (item->flags & 1) {
        func_8003F1DC(&item->model);
        item->flags = 0;
        if (item->prev != NULL) {
            item->prev->next = item->next;
        } else {
            state->head = item->next;
        }
        if (item->next != NULL) {
            item->next->prev = item->prev;
        } else {
            state->tail = item->prev;
        }
        state->used -= 1;
    }
}
void func_87F0277C(void *arg0) {
    D_87F119D8 = arg0;
    D_87F119DC = ((F2684State *)arg0)->head; // PORT: typed slots
    while (D_87F119DC != NULL) {
        if (((MinigameModelSlot *)D_87F119DC)->flags & 1) {
            if (((MinigameModelSlot *)D_87F119DC)->update != NULL) {
                ((MinigameModelSlot *)D_87F119DC)->update();
            }
            ((MinigameModelSlot *)D_87F119DC)->frames++;
        }
        D_87F119DC = ((MinigameModelSlot *)D_87F119DC)->next;
    }
}

s32 func_87F02800(s32 arg0, S1_unk_D_86002F58_004_000 *arg1) {
    u8 *resource;
    u8 *position;

    if (arg0 == 2) {
        resource = arg1->unk_000.unk_14;
        position = *(u8 **)(resource + 0x20);
        arg1->unk_024.x = *(f32 *)(position + 4);
        arg1->unk_024.y = *(f32 *)(position + 8);
        arg1->unk_024.z = *(f32 *)(position + 0xC);
        if (*(u8 **)position != NULL) {
            arg1->unk_024.x += *(f32 *)(*(u8 **)position + 0x24);
            arg1->unk_024.y += *(f32 *)(*(u8 **)position + 0x28);
            arg1->unk_024.z += *(f32 *)(*(u8 **)position + 0x2C);
        }
    }
    return 1;
}

/* mkdraft:func_87F02878 begin */
// PORT: func_8004C990 is declared in port_types.h
extern u8 *func_8004CA60(u8 *arg0);// PORT: as defined in game/src/4CC20.c
extern void GeoRender_ApplyMaterialState(void);
extern s32 D_87F0F640[];
extern s32 D_87F0F650[];
extern Gfx D_87F0F6C0[];
// PORT: func_8004C990 is declared in port_types.h
extern void func_8003CD84(void);


s32 func_87F02878(s32 arg0, s32 arg1) {
    S1_unk_D_86002F58_004_000 *context;
    void *record;
    u8 *tex;
    u8 index;
    s32 palette;
    s32 texture;
    Gfx *gfx;

    context = D_8009491C;
    if (arg0 == 5) {
        record = context->unk_000.unk_14;
        if (!(*(s32 *)((u8 *)record + 0xC) & 0x10000000)) {
            tex = *(u8 **)((u8 *)record + 0x20);
            index = tex[0x10];
            if (tex[0x11] & (1 << index)) {
                palette = *(s32 *)((u8 *)D_87F0F650 + index * 4);
            } else {
                palette = D_87F0F640[index];
            }
            texture = func_8004CA60(func_8004C990(0x1B2, palette));
            gDPPipeSync(D_800D0510++);
            { Gfx *segment = D_800D0510++;
            segment->words.w1 = texture;
            segment->words.w0 = 0xDB06003C; }
            { Gfx *segment = D_800D0510++;
            segment->words.w0 = 0xFB000000;
            segment->words.w1 = _SHIFTL(tex[0x13], 16, 8) | _SHIFTL(tex[0x14], 8, 8) | _SHIFTL(tex[0x15], 0, 8) | _SHIFTL(tex[0x12], 24, 8); }
            gSPDisplayList(D_800D0510++, D_87F0F6C0);
            GeoRender_ApplyMaterialState();
        }
    }
    return 1;
}
/* mkdraft:func_87F02878 end */

void func_87F029B8(s32 arg0, u8 arg1) {
    func_87F029EC(&D_87F119C0, (u8 *)arg0, arg1);
}

// PORT: main_pool_get_available is declared in main_pool.h
// PORT: MainPool_AllocState is declared in main_pool.h
// PORT: MainPool_AllocAligned is declared in main_pool.h
extern void *process_geo_layout(void *, void *);
// PORT: MainPool_FinalizeAllocation is declared in main_pool.h
extern void func_80037E3C(void *, s32 (*)(s32, u8 *), void *);
extern void func_8003F114(u8 *, s16, s16, void *);
extern void *Vec3f_SetComponentsDuplicate(void *, f32, f32, f32);

void func_87F029EC(void *arg0, u8 *arg1, u8 arg2) {
    u8 *pool;
    u8 *object;
    u8 *model;
    s32 i;
    s32 offset;

    pool = MainPool_AllocState(main_pool_get_available(), 0);
    *(u8 **)(arg1 + 20) = (u8 *)MainPool_AllocAligned(pool, 1584, 4);
    *(u8 **)(arg1 + 24) = (u8 *)MainPool_AllocAligned(pool, 96, 4);
    *(void **)(arg1 + 28) = process_geo_layout(pool, D_87F0F728);
    MainPool_FinalizeAllocation(pool);
    func_8004C8C0(434);
    func_87F0252C(arg0, (F2684State *)arg1, *(u8 **)(arg1 + 20), 4);
    for (i = 0; i != 4; i++) {
        object = func_87F025B8(arg1, NULL);
        if (object != NULL) {
            offset = i * 24;
            model = object + 36;
            func_80037E3C(model, func_87F02800, object);
            *(u8 **)(object + 32) = *(u8 **)(arg1 + 24) + offset;
            func_8003F1DC(model);
            func_8003F114(model, 0, -1, *(void **)(arg1 + 28));
            object[38] |= 8;
        }
    }
    (*(u8 **)(arg1 + 24))[18] = 0xFF;
    (*(u8 **)(arg1 + 24))[19] = 0xFF;
    (*(u8 **)(arg1 + 24))[20] = 0xFF;
    (*(u8 **)(arg1 + 24))[21] = 0xFF;
    (*(u8 **)(arg1 + 24))[17] = arg2 & 1;
    (*(u8 **)(arg1 + 24))[16] = 0;
    *(s32 *)(*(u8 **)(arg1 + 24) + 0) = 0;
    Vec3f_SetComponentsDuplicate(*(u8 **)(arg1 + 24) + 4, 0.0f, 0.0f, 0.0f);
    (*(u8 **)(arg1 + 24))[42] = 0xFF;
    (*(u8 **)(arg1 + 24))[43] = 0xFF;
    (*(u8 **)(arg1 + 24))[44] = 0xFF;
    (*(u8 **)(arg1 + 24))[45] = 0xFF;
    (*(u8 **)(arg1 + 24))[41] = arg2 & 2;
    (*(u8 **)(arg1 + 24))[40] = 1;
    *(s32 *)(*(u8 **)(arg1 + 24) + 24) = 0;
    Vec3f_SetComponentsDuplicate(*(u8 **)(arg1 + 24) + 28, 0.0f, 0.0f, 0.0f);
    (*(u8 **)(arg1 + 24))[66] = 0xFF;
    (*(u8 **)(arg1 + 24))[67] = 0xFF;
    (*(u8 **)(arg1 + 24))[68] = 0xFF;
    (*(u8 **)(arg1 + 24))[69] = 0xFF;
    (*(u8 **)(arg1 + 24))[65] = arg2 & 4;
    (*(u8 **)(arg1 + 24))[64] = 2;
    *(s32 *)(*(u8 **)(arg1 + 24) + 48) = 0;
    Vec3f_SetComponentsDuplicate(*(u8 **)(arg1 + 24) + 52, 0.0f, 0.0f, 0.0f);
    (*(u8 **)(arg1 + 24))[90] = 0xFF;
    (*(u8 **)(arg1 + 24))[91] = 0xFF;
    (*(u8 **)(arg1 + 24))[92] = 0xFF;
    (*(u8 **)(arg1 + 24))[93] = 0xFF;
    (*(u8 **)(arg1 + 24))[89] = arg2 & 8;
    (*(u8 **)(arg1 + 24))[88] = 3;
    *(s32 *)(*(u8 **)(arg1 + 24) + 72) = 0;
    Vec3f_SetComponentsDuplicate(*(u8 **)(arg1 + 24) + 76, 0.0f, 0.0f, 0.0f);
}
