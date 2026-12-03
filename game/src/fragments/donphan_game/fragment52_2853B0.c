#include "global.h"
#include "fragment52.h"
#include "fragments/minigame_actor_framework/fragment48.h"
#include "fragments/minigame_shared_library/fragment64.h"
#include "36300.h"
#include "3EA20.h"

// Prototypes of functions defined in other files (from their definitions; tools/add_prototypes.py)
void* func_80035A10(void*);
void func_8003F114(u8*, s16, s16, void*);
// PORT: func_8003F1DC is declared in port_types.h



/* mkdraft:func_86406EF0 begin */
extern void ModelAnim_SetAnimation(void *, s32);
#include "fragment64_shared.h"
extern void func_8003F210(void *, s32);
extern void func_8002781C(s32, u8, void *);


extern s32 ModelAnim_HasCrossedFrame(u8 *, s16); // PORT: called undeclared by the decomp (IDO declares it implicitly)
void func_86406EF0(void) {
    u8 *node;

    node = ((MinigameModelSlot *)D_87F119DC)->data;
    switch (*(s32 *)(((u8 *)D_86416C00) + 0x10)) {
    case 1:
        break;
    case 2:
        if (((MinigameModelSlot *)D_87F119DC)->model.unk_040.unk_00 != 1) {
            ModelAnim_SetAnimation(((u8 *)&((MinigameModelSlot *)D_87F119DC)->model.unk_000.unk_00), 1);
            ModelAnim_SetFrame(((u8 *)&((MinigameModelSlot *)D_87F119DC)->model.unk_000.unk_00), (s16)(func_8003570C() % 7U));
        }
        *(f32 *)(node + 0x18) += 3.5f;
        ((MinigameModelSlot *)D_87F119DC)->model.unk_024.x += ((MinigameModelSlot *)D_87F119DC)->unk_10.x * *(f32 *)(node + 0x18);
        ((MinigameModelSlot *)D_87F119DC)->model.unk_024.y += ((MinigameModelSlot *)D_87F119DC)->unk_10.y * *(f32 *)(node + 0x18);
        ((MinigameModelSlot *)D_87F119DC)->model.unk_024.z += ((MinigameModelSlot *)D_87F119DC)->unk_10.z * *(f32 *)(node + 0x18);
        if (ModelAnim_HasCrossedFrame(((u8 *)&((MinigameModelSlot *)D_87F119DC)->model.unk_000.unk_00), 1) != 0) {
            func_87C03B60(((u8 *)D_86416C00) + 0xCEC8, ((u8 *)&((MinigameModelSlot *)D_87F119DC)->model.unk_024.x), node + 0x58);
            func_8002781C(0x5F00, *(u8 *)(node + 3), node + 0x58);
        }
        break;
    }
}
/* mkdraft:func_86406EF0 end */

// PORT: func_87F026E8 is declared in port_types.h
void func_86407034(void) {
    u8 *entry = *(u8 **)((u8 *)D_86416C00 + 0xEC);

    if (entry != NULL) {
        do {
            func_87F026E8((u8 *)D_86416C00 + 0xE0, entry);
            entry = *(u8 **)(entry + 4);
        } while (entry != NULL);
    }
}

// PORT: func_87F025B8 is declared in port_types.h
void func_8640708C(void) {
    s32 i;
    u8 *node;
    u8 *rec;

    for (i = 0; i < *(s32 *)(((u8 *)D_86416C00) + 0xE0); i++) {
        node = func_87F025B8(((u8 *)D_86416C00) + 0xE0, func_86406EF0);
        if (node != NULL) {
            func_8003F1DC(node + 0x24);
            func_8003F114(node + 0x24, 0, -1, *(void **)(((u8 *)D_86416C00) + 0x788 + i * 4));
            ModelAnim_SetAnimation(node + 0x24, 0);
            ModelAnim_SetFrame(node + 0x24, (s16)(func_8003570C() & 0xF));
            rec = ((u8 *)D_86416C00) + 0xCB8C + i * 0x5C;
            *(u8 **)(node + 0x20) = rec;
            func_87F06430(node + 0x48, i);
            *(f32 *)(node + 0x5C) = 0.04f;
            *(f32 *)(node + 0x58) = 0.04f;
            *(f32 *)(node + 0x54) = 0.04f;
            *(f32 *)(node + 0x4C) -= 17.0f;
            *(s16 *)(node + 0x42) = 0x71C;
            *(f32 *)(node + 0x10) = 0.0f - D_80088014 / D_80089014 * 1000.0f * 1.3333334f * -0.465625f;
            *(f32 *)(node + 0x14) = -100.0f - *(f32 *)(node + 0x4C);
            *(f32 *)(node + 0x18) = 1000.0f - *(f32 *)(node + 0x50);
            func_80035A10((void *)(node + 0x10));
            *(f32 *)(rec + 0x18) = 0.0f;
        }
    }
}
