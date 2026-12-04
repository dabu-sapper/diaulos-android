#include "global.h"
#include "fragment64.h"
#include "3A00.h"
#include "3280.h"
#include "geo.h"


// PORT: main_pool_get_available is declared in main_pool.h
// PORT: MainPool_AllocState is declared in main_pool.h
// PORT: MainPool_AllocAligned is declared in main_pool.h
// PORT: MainPool_FinalizeAllocation is declared in main_pool.h
extern void *process_geo_layout(void *, void *);
extern s32 func_8004C8C0(u16);
// PORT: func_87F0252C is declared in port_types.h

// PORT: typed (the pool's pointers were 32-bit fields at N64 offsets; slots and records are host-sized)
void func_87F034F0(void *arg0, MinigameFollowFxPool *arg1, s32 arg2) {
    s32 i;
    void *pool;

    pool = MainPool_AllocState(main_pool_get_available(), 0);
    arg1->slots = MainPool_AllocAligned(pool, arg2 * sizeof(MinigameModelSlot), 4);
    arg1->records = MainPool_AllocAligned(pool, arg2 * sizeof(MinigameFollowFx), 4);
    arg1->geo[0] = process_geo_layout(pool, D_87F0F8E8);
    arg1->geo[1] = process_geo_layout(pool, D_87F0F9C8);
    MainPool_FinalizeAllocation(pool);
    func_8004C8C0(224);
    func_8004C8C0(225);
    func_87F0252C(arg0, &arg1->pool, arg1->slots, arg2);
    for (i = 0; i < arg2; i++) {
        arg1->records[i].owner = arg1;
        arg1->slots[i].data = &arg1->records[i];
    }
}



void func_87F03700(MinigameFollowFxPool *arg0, s32 arg1) { // PORT: arg0 is a pointer (was s32)
    func_87F034F0(&D_80126420, arg0, arg1);
}

// PORT: func_87F026E8 is declared in port_types.h
extern void func_87F05FB0(f32 [4][4], f32 [4][4], f32 *, u16 *, void *);
s32 func_87F03730(s32 arg0, S1_unk_D_86002F58_004_000 *arg1) {
    MinigameModelSlot *object = (MinigameModelSlot *)arg1->unk_000.unk_14;
    MinigameFollowFx *record = object->data;
    S1_unk_D_86002F58_004_000 *model = &object->model;

    if (D_80094904 != record->stamp && arg0 == 2) {
        object->frames++;
        record->frame++;
        if (object->frames > record->life) {
            func_87F026E8(&record->owner->pool, object);
        } else {
            switch (record->mode) {
            case 0:
                model->unk_01E.z += 127;
                break;
            case 1:
                break;
            }
            model->unk_024.x = record->offset.x;
            model->unk_024.y = record->offset.y;
            model->unk_024.z = record->offset.z;
            if (record->target != NULL) {
                model->unk_024.x += record->target->unk_024.x;
                model->unk_024.y += record->target->unk_024.y;
                model->unk_024.z += record->target->unk_024.z;
            }
            func_87F05FB0((f32 (*)[4])&model->unk_060, (f32 (*)[4])D_80094908->unk_60.mtxf.mf, &model->unk_024.x,
                          (u16 *)&model->unk_01E, &model->unk_030.x);
        }
    }
    record->stamp = D_80094904;
    return 0; // PORT: the decomp returned nothing; callers ignore the result
}

// PORT: func_87F025B8 is declared in port_types.h
extern void func_80037E3C(void *, s32 (*)(s32, u8 *), void *);
// PORT: func_8003F1DC is declared in port_types.h
extern void func_8003F114(u8 *, s16, s16, void *);
MinigameModelSlot *func_87F03884(MinigameFollowFxPool *arg0, s32 arg1, S1_unk_D_86002F58_004_000 *arg2, f32 arg3,
                                 f32 arg4, f32 arg5, s16 arg6, f32 arg7, s32 arg8) {
    MinigameModelSlot *object;
    MinigameFollowFx *record;

    object = func_87F025B8(&arg0->pool, NULL);
    if (object != NULL) {
        func_80037E3C((S1_GraphNode *)&object->model, (void *)func_87F03730, object);
        func_8003F1DC(&object->model);
        func_8003F114((u8 *)&object->model, 0, -1, arg0->geo[0]); // PORT: both modes use the first sprite (the decomp read +28 in each case)
        record = object->data;
        object->model.unk_000.unk_02 |= 0x10;
        record->mode = arg1;
        record->life = arg8;
        record->stamp = D_80094904;
        record->frame = 0;
        record->offset.x = arg3;
        record->offset.y = arg4;
        record->offset.z = arg5;
        record->target = arg2;
        object->model.unk_024.x = arg3;
        object->model.unk_024.y = record->offset.y;
        object->model.unk_024.z = record->offset.z;
        if (record->target != NULL) {
            object->model.unk_024.x += record->target->unk_024.x;
            object->model.unk_024.y += record->target->unk_024.y;
            object->model.unk_024.z += record->target->unk_024.z;
        }
        object->model.unk_030.x = arg7;
        object->model.unk_030.y = arg7;
        object->model.unk_030.z = arg7;
        object->model.unk_01E.z = arg6;
    }
    return object;
}

/* mkdraft:func_87F039F0 begin */
extern void GeoRender_ApplyMaterialState(void);
// PORT: func_8004C990 is declared in port_types.h
extern u8 *func_8004CA60(u8 *arg0);// PORT: as defined in game/src/4CC20.c

// On animation event 5, selects the palette row from the object's entry byte and
// emits pipe sync, env/prim color, a texture segment and a display list, then
// calls GeoRender_ApplyMaterialState.


void func_87F039F0(s32 arg0, s32 arg1) {
    s32 pad[4]; // FAKE: unused frame slots at 0x20-0x2F; texture and list land at 0x1C and 0x18 only because of them; diff score 26 without.
    s32 texture;
    u8 *list;
    MinigameFollowFx *entry;
    s32 index;

    if (arg0 == 5) {
        // karodo: both reads below are dead, but each makes one pointer load of
        // the entry chain a two-use web, so uopt colors the two heads $v0/$v1
        // instead of the single-use $t6/$t7; that shifts the tail's t-register
        // ring to start at $t9. Diff score 210 without the first line, 230
        // without the second, 230 without both.
        if (D_8009491C == 0) {}
        if (D_8009491C->unk_000.unk_14 == 0) {}
        entry = ((MinigameModelSlot *)D_8009491C->unk_000.unk_14)->data;
        // FAKE: the entry byte is loaded into the first parameter, whose variable
        // is already colored $a0 (it is compared with 5 and never spilled), so the
        // reassigned web keeps $a0, where the target's lbu lands. Loading into a
        // local, into the stack-homed second parameter, or reading entry[0x1C]
        // directly colors the load $v0. Diff score 15 without this assignment.
        arg0 = entry->mode;
        switch (arg0) {
        case 0:
            index = entry->frame;
            index %= 16;
            index /= 2;
            texture = func_8004CA60(func_8004C990(0xE0, D_87F0F660[index]) /* PORT: an extra argument dropped */);
            list = (u8 *)D_87F0F880;
            break;
        case 1:
            index = entry->frame;
            index %= 16;
            index /= 2;
            texture = func_8004CA60(func_8004C990(0xE1, D_87F0F668[index]) /* PORT: an extra argument dropped */);
            list = (u8 *)D_87F0F960;
            break;
        }
        gDPPipeSync(D_800D0510++);
        gDPSetEnvColor(D_800D0510++, 255, 255, 255, 255);
        gDPSetPrimColor(D_800D0510++, 0, 0, 255, 255, 0, 255);
        gSPSegment(D_800D0510++, 0xF, texture); /* PORT: was a hand-built segment word storing a (u32) host pointer */
        gSPDisplayList(D_800D0510++, list);
        GeoRender_ApplyMaterialState();
    }
}
/* mkdraft:func_87F039F0 end */

// PORT: func_87F02684 is declared in port_types.h
void func_87F03B8C(F2684State *arg0) { // PORT: arg0 passes through in $a0 (the decomp dropped it)
    func_87F02684(arg0);
}
