#include "global.h"
#include "fragment26.h"


// PORT: the callback's node is the host graph node (was a flat N64 view {pad[4]; flag; pad[12]; range}): the flag is
// the previous sibling's render bit (bit 0 of unk_01, as Stadium 1's GraphNode.prevSibling->flags), the range the
// callback data (three big-endian u16 in ROM models). The model part's animation is S1_unk_D_86002F58_004_000.unk_040.
static AnimationFrameRange26 Port_PdlFrameRange(const void *data) {
    const u8 *p = data;
    AnimationFrameRange26 range = { 0xFFFF, 0, 0 };

    if (p != NULL) {
        range.animationId = (u16)((p[0] << 8) | p[1]);
        range.firstFrame = (u16)((p[2] << 8) | p[3]);
        range.lastFrame = (u16)((p[4] << 8) | p[5]);
    }
    return range;
}

/**
 * Geo callback. Sets the previous sibling's render bit while the current model part plays the animation and inclusive
 * frame range in the callback data, and clears it otherwise. Same body as Stadium 1's DisplayList_SetFlagInRange
 * (model_callback_library_2590C0.c there).
 */
void DisplayList_SetFlagInRange(s32 arg0, S1_GraphNode *arg1) {
    s32 temp_a2;
    s32 var_v1;
    AnimationFrameRange26 range;
    AnimationFrameRange26 *temp_v0 = &range;
    S1_unk_D_86002F58_004_000 *model = D_8009491C;

    if (arg0 == 2) {
        range = Port_PdlFrameRange(arg1->unk_14);
        var_v1 = 0;
        if (model->unk_040.unk_00 == temp_v0->animationId) {
            temp_a2 = ((s32) model->unk_040.unk_08 >> 16) & 0xFFFF;
            if ((temp_a2 >= (s32) temp_v0->firstFrame) && ((s32) temp_v0->lastFrame >= temp_a2)) {
                var_v1 = 1;
            }
        }
        if (var_v1 == 1) {
            arg1->unk_04->unk_01 |= 1;
            return;
        }
        arg1->unk_04->unk_01 &= 0xFFFE;
    }
}

/**
 * Geo callback. The inverse of DisplayList_SetFlagInRange: the previous sibling is drawn outside the range.
 */
void DisplayList_SetFlagOutOfRange(s32 arg0, S1_GraphNode *arg1) {
    s32 temp_a2;
    s32 var_v1;
    AnimationFrameRange26 range;
    AnimationFrameRange26 *temp_v0 = &range;
    S1_unk_D_86002F58_004_000 *model = D_8009491C;

    if (arg0 == 2) {
        range = Port_PdlFrameRange(arg1->unk_14);
        var_v1 = 1;
        if (model->unk_040.unk_00 == temp_v0->animationId) {
            temp_a2 = ((s32) model->unk_040.unk_08 >> 16) & 0xFFFF;
            if ((temp_a2 >= (s32) temp_v0->firstFrame) && ((s32) temp_v0->lastFrame >= temp_a2)) {
                var_v1 = 0;
            }
        }
        if (var_v1 == 1) {
            arg1->unk_04->unk_01 |= 1;
            return;
        }
        arg1->unk_04->unk_01 &= 0xFFFE;
    }
}

// TODO(port): func_81003D50/func_81003DAC still use the N64 view of their node (unk_14 at 0x14, u16 at 0x1C, s16 at
// 0x20): the node type is not known yet, so it has no host struct. No model reached them so far.
extern s32 ModelAnim_ResolveEventIndex();
void func_81003D50(Func81003D50StateAlt *arg0, s32 arg1, Func81003D50TableAlt *arg2) {
    arg0->unk_20 = -1;
    arg0->unk_1C = *(u8 *)(ModelAnim_ResolveEventIndex(arg1, arg2->unk_0C, arg0->unk_14) + arg2->unk_10);
}

// PORT: D_80094920 is declared in 229E0.h
void func_81003DAC(s32 arg0, Func81003D50StateAlt *arg1) {
    Func81003D50StateAlt *state = arg1;
    s32 frame;
    Func81003DACEntryAlt *entry;

    switch (arg0) {
        case 0:
            state->unk_14 = (void *)(s32)state->unk_20;
            break;
        case 2:
            if ((D_8009491C != NULL) && (D_80094920 != NULL)) {
                frame = (s8)((S1_unk_D_86002F58_004_000 *)D_8009491C)->poolIndex; // PORT: typed (was byte 0xA6)
                // PORT: the type 0xE node's getAnimationBank (was a call through N64 +0x2C); the host SceneProcessedModel
                entry = *(Func81003DACEntryAlt **)((SceneProcessedModel *)Port_ModelAnimationBank(D_80094920, 0))->eventTracks;
                if (frame < 0 || frame >= entry->unk_0A) {
                    frame = 0;
                }
                func_81003D50(state, frame, entry);
            }
            break;
        default:
            break;
    }
}
