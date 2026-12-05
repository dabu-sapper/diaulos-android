#include "global.h"
#include "fragment50.h"
#include "fragments/minigame_shared_library/fragment64.h"
#include "36300.h"
#include "3EA20.h"
#include "4CC20.h"
#include "3280.h"
#include "3A00.h"


// PORT: func_8003F1DC is declared in port_types.h
#include "fragment64_shared.h"
extern void func_8003F1DC(void *);
extern void func_8003F114(u8 *, s16, s16, void *);
extern s32 ModelAnim_SetAnimation(void *, s32);
// PORT: func_87F025B8 is declared in port_types.h
// PORT: func_87F02684 is declared in port_types.h
// PORT: func_8004DDF4 is declared in 4CC20.h
// PORT: main_pool_get_available is declared in main_pool.h
// PORT: MainPool_AllocState is declared in main_pool.h
// PORT: MainPool_FinalizeAllocation is declared in main_pool.h

// PORT: func_87F0252C is declared in port_types.h

void SceneModels_SelectAlternateAnimation(void) {
    switch (*(s32 *)(D_8620E198 + 232)) {
    case 1: break;
    case 2:
        if (((MinigameModelSlot *)D_87F119DC)->model.unk_040.unk_00 == 0) {
            func_8003F1DC((u8 *)&((MinigameModelSlot *)D_87F119DC)->model.unk_000.unk_00);
            func_8003F114(((u8 *)&((MinigameModelSlot *)D_87F119DC)->model.unk_000.unk_00), 0, -1, (*(SceneModelResources *)(D_8620E198 + 332))[((MinigameModelSlot *)D_87F119DC)->dataIndex][1]);
            if (func_8003570C() % 5 == 0) {
                ModelAnim_SetAnimation(((u8 *)&((MinigameModelSlot *)D_87F119DC)->model.unk_000.unk_00), 4);
                ModelAnim_SetFrame(((u8 *)&((MinigameModelSlot *)D_87F119DC)->model.unk_000.unk_00), 7);
            } else {
                ModelAnim_SetAnimation(((u8 *)&((MinigameModelSlot *)D_87F119DC)->model.unk_000.unk_00), 3);
                ModelAnim_SetFrame(((u8 *)&((MinigameModelSlot *)D_87F119DC)->model.unk_000.unk_00), 7);
            }
        }
        break;
    }
}

void func_8620736C(void) {
    func_87F02684(((u8 *)D_8620E198) + 0x728C8);
}

void func_8620739C(void) {
    func_87F0277C(((u8 *)D_8620E198) + 0x728C8);
}

void SceneModels_CreatePairs(void) {
    s32 index;
    u8 *item;
    for (index = 0; index < 4; index++) {
        item = func_87F025B8(D_8620E198 + 469192, SceneModels_SelectAlternateAnimation);
        if (item != 0) {
            func_8003F1DC(item + 36);
            func_8003F114(item + 36, 0, -1, (*(SceneModelResources *)(D_8620E198 + 332))[index][0]);
            ModelAnim_SetAnimation(item + 36, 0);
            ModelAnim_SetFrame(item + 36, func_8003570C() % (*(u16 *)(*(u8 **)(item + 104) + 10) + 1));
            func_87F06430((f32 *)(item + 72), index);
            *(f32 *)(item + 92) = 0.08f;
            *(f32 *)(item + 88) = 0.08f;
            *(f32 *)(item + 84) = 0.08f;
            *(f32 *)(item + 76) -= 7.0f;
            *(s32 *)(item + 32) = index;
        }
        item = func_87F025B8(D_8620E198 + 469192, 0);
        if (item != 0) {
            func_8003F1DC(item + 36);
            func_8003F114(item + 36, 0, -1, *(void **)(D_8620E198 + 364));
            func_87F06430((f32 *)(item + 72), index);
            *(f32 *)(item + 92) = 0.125f;
            *(f32 *)(item + 88) = 0.125f;
            *(f32 *)(item + 84) = 0.125f;
            *(f32 *)(item + 72) += 2.5f;
            *(f32 *)(item + 76) -= 23.0f;
        }
    }
}

void func_862075BC(void) {
    s32 handle;
    func_8004DDF4(0xB7);
    handle = MainPool_AllocState(main_pool_get_available(), 0);
    *(s32 *)(((u8 *)D_8620E198) + 0x16C) = WidgetTree_RunMessagePanelSilent(handle, 0xB7);
    MainPool_FinalizeAllocation(handle);
    func_87F0252C(D_87F15B70, ((u8 *)D_8620E198) + 0x728C8, ((u8 *)D_8620E198) + 0x728DC, 8);
}
