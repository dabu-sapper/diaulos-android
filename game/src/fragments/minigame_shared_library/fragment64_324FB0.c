#include "global.h"
#include "fragment64.h"
#include "3280.h"
#include "3A00.h"
#include "4CC20.h"
#include "fragment64.h"
#include "geo.h"


extern void GraphNode_RemoveChild(S1_GraphNode *root, S1_GraphNode *node); // PORT: as defined in game/src/38A00.c

// Removes every child of graph container arg0.
// PORT: typed S1_GraphNode (was F2340State with the first child at N64 +0xC, which read the wrong host field and never
// emptied the list: Mini-Game Park hung on leaving the select screen).
void func_87F02340(S1_GraphNode *arg0) {
    S1_GraphNode *node;
    node = (S1_GraphNode *)arg0->unk_0C;
    while (node) {
        GraphNode_RemoveChild(arg0, node);
        node = (S1_GraphNode *)arg0->unk_0C;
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
        GraphNode_RemoveChild(arg0, (S1_GraphNode *)&item->model);
        i += 1;
        item++;
    }
}

// Resets a slot's model: no rotation or position, unit scale, white colours, no animation.
// PORT: typed (the decomp wrote the model at N64 offsets, which miss the host fields; scale stayed 0)
void func_87F0242C(void *arg0) {
    S1_unk_D_86002F58_004_000 *model = arg0;

    model->unk_01E.x = model->unk_01E.y = model->unk_01E.z = 0;
    model->animType = 0;
    model->modelId = 0;
    model->materialAlpha = 0xFF;
    model->textureMode = 0;
    model->unk_0A0.rgba = 0xFFFFFF00;
    model->unk_03C.rgba = 0xFFFFFF00;
    model->unk_040.unk_00 = 0;
    model->unk_040.unk_04 = NULL;
    model->unk_040.unk_08 = 0;
    model->unk_040.unk_0C = 0x10000;
    model->unk_040.unk_12 = 0;
    model->unk_054.unk_00 = 0;
    model->unk_054.unk_04 = NULL;
    model->unk_054.unk_08 = 0;
    model->unk_054.unk_0A = 0;
    model->unk_000.unk_02 = 0;
    model->unk_000.unk_03 = 0;
    model->unk_030.x = model->unk_030.y = model->unk_030.z = 1.0f;
    model->unk_024.x = model->unk_024.y = model->unk_024.z = 0.0f;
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
    MinigameMarkerRecord *record; // PORT: typed (was the slot's data read at N64 offsets)

    if (arg0 == 2) {
        record = ((MinigameModelSlot *)arg1->unk_000.unk_14)->data;
        arg1->unk_024.x = record->offset.x;
        arg1->unk_024.y = record->offset.y;
        arg1->unk_024.z = record->offset.z;
        if (record->follow != NULL) {
            arg1->unk_024.x += record->follow->unk_024.x;
            arg1->unk_024.y += record->follow->unk_024.y;
            arg1->unk_024.z += record->follow->unk_024.z;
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
    u8 *texture;
    Gfx *gfx;

    context = D_8009491C;
    if (arg0 == 5) {
        record = context->unk_000.unk_14;
        if (!(((MinigameModelSlot *)record)->flags & 0x10000000)) {
            tex = (u8 *)((MinigameModelSlot *)record)->data;
            index = ((MinigameMarkerRecord *)tex)->index;
            if (((MinigameMarkerRecord *)tex)->humanMask & (1 << index)) {
                palette = *(s32 *)((u8 *)D_87F0F650 + index * 4);
            } else {
                palette = D_87F0F640[index];
            }
            texture = func_8004CA60(func_8004C990(0x1B2, palette));
            gDPPipeSync(D_800D0510++);
            gSPSegment(D_800D0510++, 0xF, texture); // PORT: was a hand-built G_MOVEWORD with the pointer in an s32 word
            gDPSetEnvColor(D_800D0510++, ((MinigameMarkerRecord *)tex)->color[0], ((MinigameMarkerRecord *)tex)->color[1],
                           ((MinigameMarkerRecord *)tex)->color[2], ((MinigameMarkerRecord *)tex)->color[3]);
            gSPDisplayList(D_800D0510++, D_87F0F6C0);
            GeoRender_ApplyMaterialState();
        }
    }
    return 1;
}
/* mkdraft:func_87F02878 end */

void func_87F029B8(MinigameMarkers *arg0, u8 arg1) { // PORT: arg0 is the markers (was s32)
    func_87F029EC(&D_87F119C0, arg0, arg1);
}

// PORT: main_pool_get_available is declared in main_pool.h
// PORT: MainPool_AllocState is declared in main_pool.h
// PORT: MainPool_AllocAligned is declared in main_pool.h
extern void *process_geo_layout(void *, void *);
// PORT: MainPool_FinalizeAllocation is declared in main_pool.h
extern void func_80037E3C(void *, s32 (*)(s32, u8 *), void *);
extern void func_8003F114(u8 *, s16, s16, void *);
extern void *Vec3f_SetComponentsDuplicate(void *, f32, f32, f32);

// Sets up the four player markers (texture file 0x1B2, whose entries 1-5 hold the COM and 1P-4P badges).
// PORT: typed with host structs (were N64 offsets): slots are MinigameModelSlot, records MinigameMarkerRecord.
void func_87F029EC(void *arg0, MinigameMarkers *arg1, u8 arg2) {
    void *pool;
    MinigameModelSlot *object;
    S1_unk_D_86002F58_004_000 *model;
    s32 i;

    pool = MainPool_AllocState(main_pool_get_available(), 0);
    arg1->slots = MainPool_AllocAligned(pool, 4 * sizeof(MinigameModelSlot), 4);
    arg1->records = MainPool_AllocAligned(pool, 4 * sizeof(MinigameMarkerRecord), 4);
    arg1->geo = process_geo_layout(pool, D_87F0F728);
    MainPool_FinalizeAllocation(pool);
    func_8004C8C0(434);
    func_87F0252C(arg0, &arg1->pool, arg1->slots, 4);
    for (i = 0; i != 4; i++) {
        object = func_87F025B8(&arg1->pool, NULL);
        if (object != NULL) {
            model = &object->model;
            func_80037E3C(model, func_87F02800, object);
            object->data = &arg1->records[i];
            func_8003F1DC(model);
            func_8003F114((u8 *)model, 0, -1, arg1->geo);
            object->model.unk_000.unk_02 |= 8; // slot + 0x26
        }
    }
    for (i = 0; i < 4; i++) {
        MinigameMarkerRecord *record = &arg1->records[i];
        record->color[0] = 0xFF;
        record->color[1] = 0xFF;
        record->color[2] = 0xFF;
        record->color[3] = 0xFF;
        record->humanMask = arg2 & (1 << i);
        record->index = i;
        record->follow = NULL;
        Vec3f_SetComponentsDuplicate(&record->offset, 0.0f, 0.0f, 0.0f);
    }
}
