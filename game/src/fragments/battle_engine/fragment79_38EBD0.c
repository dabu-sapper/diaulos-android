#include "global.h"
#include "fragment79.h"

// Prototypes of functions defined in other files (from their definitions; tools/add_prototypes.py)
void ModelAnim_SetFrame(u8*, s16);
s32 func_8411E1F8(ActivePokemon *);
// PORT: ModelAnim_SetResourceAnimation is declared in port_types.h
s32 SceneObject_SetModelVariant(u8*, s32, u16);



/* mkdraft:func_8411F340 begin */
extern void GfxImage_SetRenderTarget(Gfx **, void *);
extern void GfxImage_FillCurrent(Gfx **, u16);
extern void Geo_RenderRootNode(u8 *);
extern Gfx *D_800D0510;


void func_8411F340(u8 *arg0, void *arg1) {
    u8 *sub = *(u8 **)(arg0 + 0xC);
    UnkStruct8411F340 saved;

    if (sub[1] & 0x10) {
        saved = *(UnkStruct8411F340 *)(sub + 0x18);
        *(s16 *)(sub + 0x1C) = 0;
        *(s16 *)(sub + 0x1E) = 0;
        *(s16 *)(sub + 0x20) = 0x20;
        *(s16 *)(sub + 0x22) = 0x20;
        GfxImage_SetRenderTarget(&D_800D0510, arg1);
        GfxImage_FillCurrent(&D_800D0510, 0x4A53);
        Geo_RenderRootNode(arg0);
        sub[1] &= ~0x10;
        *(UnkStruct8411F340 *)(sub + 0x18) = saved;
    }
}
/* mkdraft:func_8411F340 end */

extern u8 *D_84193DD0;
extern void Vec3f_SetComponentsDuplicate(f32 *, f32, f32, f32);
extern void func_8003F114(u8 *, s16, s16, void *);
// PORT: func_8003F1DC is declared in port_types.h
void func_8411F400(s32 arg0, ActivePokemon *arg1) {
    u8 *node;
    s32 animation;
    s32 index;

    if (arg1 == D_84191208) {
        node = D_84193F88;
        animation = 1;
    } else {
        node = D_84193F8C;
        animation = 2;
    }
    func_8003F1DC(node);
    func_8003F114(node, animation, arg1->unk_658,
                  PokeIcon_GetLoadedGeometry(arg1->unk_5C0));
    index = func_8411E1F8(arg1);
    // FAKE: the (u32) round trip on D_84193DD0; diff score 20 without it.
    SceneObject_SetModelVariant(node, arg1->displayObject.modelId, *(u16 *)((u8 *)(u32)D_84193DD0 + (index << 4) + 0x14));
    ModelAnim_SetResourceAnimation(arg1->unk_5C0, node, 0);
    ModelAnim_SetFrame(node, *(s16 *)(arg1->unk_668 + 0x10));
    node[2] &= ~0x40;
    Vec3f_SetComponentsDuplicate((f32 *)(node + 0x24), 0.0f, 0.0f, 0.0f);
}

extern void Vec3f_SetComponentsDuplicate(f32 *, f32, f32, f32);
extern void Camera_ComputeEyeFromAngles(void *, void *, s32, s32, s32);
void func_8411F4F4(u8 *arg0, ActivePokemon *arg1) {
    Vec3f_SetComponentsDuplicate((f32 *)(arg0 + 0xB4), *(f32 *)(arg1->unk_668 + 8), *(f32 *)(arg1->unk_668 + 0xC), 0.0f);
    Camera_ComputeEyeFromAngles(arg0 + 0xB4, arg0 + 0xA8, *(s32 *)(arg1->unk_668 + 4), *(s16 *)(arg1->unk_668 + 0), *(s16 *)(arg1->unk_668 + 2));
}

extern void func_8411F400(s32, ActivePokemon *);
extern void func_8411F4F4(u8 *, ActivePokemon *);
void func_8411F558(u8 *arg0, ActivePokemon *arg1) {
    func_8411F400(arg0, arg1);
    func_8411F4F4(arg0, arg1);
    arg0[1] |= 0x10;
}

// PORT: main_pool_alloc is declared in main_pool.h
void func_8411F598(void) {
    D_84193F80[0] = main_pool_alloc(0x19C, 0);
    D_84193F80[1] = main_pool_alloc(0x19C, 0);
    D_84193F88 = D_84193F80[0];
    D_84193F8C = D_84193F80[1];
}

// PORT: func_8003F018 is declared in port_types.h
void func_8411F5F4(s32 arg0, s32 arg1) {
    *(s32 *)(D_84193F88 + 0x168) = arg0;
    func_8003F018(D_84193F88);
    func_8411F400(arg0, D_84191208);
    func_8411F4F4(arg0, D_84191208);
    *(s32 *)(D_84193F8C + 0x168) = arg1;
    func_8003F018(D_84193F8C);
    func_8411F400(arg1, D_8419120C);
    func_8411F4F4(arg1, D_8419120C);
}

void func_8411F688(u8 *arg0, s32 arg1) {}

extern void func_8411F5F4(s32, s32);
s32 func_8411F694(s32 arg0, s32 arg1, s32 arg2) {
    switch (arg0) {
    case 0: func_8411F598(); break;
    case 1:
    case 2: func_8411F688((u8 *)arg1, arg2); break;
    case 3: func_8411F5F4(arg1, arg2); break;
    }
    return 0;
}
