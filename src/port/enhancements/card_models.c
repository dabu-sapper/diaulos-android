// The summary cards' 3D models (hippodrome-utils docs/specs/PARTY_SUMMARY_BARS.md, "Model"), as Stadion's
// card_models.c: every card shows its own copy of the Pokémon's model, animated, drawn by the game's own model
// renderer the way the rental and registration screens draw their model previews (43700.c ModelPreview_*: the preview
// scene D_80094C64, a camera, a light and the model node; the model and its idle animation loaded by the scene worker,
// 41B60.c, into a SceneLoadContext of the card's own). Compiled with the game code.
//
// The copies live outside the game's memory pools (host buffers of their own), so the battle's allocations do not
// change; each copy also carries its own species effect state (the model callback library keeps its particles in the
// model data). Each frame, after the battle's HUD, they are drawn into one off-screen picture per side (a
// libultraship framebuffer that summary_bars.cpp creates and shows: G_SETFB), one cell per card.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "global.h"
#include "geo.h"
#include "43700.h"
#include "memmap.h"
#include "main_pool.h"

#include "enhancements/enhancements.h"
#include "enhancements/card_models.h"

#define CARD_LAYOUT_POOL 0x8000   // the preview scene's nodes
#define CARD_MODEL_BUFFER 0x60000 // the model and one animation (PokeIcon_AllocLoadContext's 0x26000, host-sized)
#define CARD_MODEL_DL_ROOM (0x8000 / 8 * (s32)sizeof(Gfx)) // a model's display list (N64 bytes, host-sized)
#define IDLE_ANIM 1 // the previews' idle (ModelPreview_RefreshSelection)

extern Gfx *D_800D0510; // the frame's display list
extern u8 D_80094C64;   // the model preview scene's geo layout
extern void *D_80126F40; // its model node, reported while it is built (func_80042B00)
extern void Gfx_ApplyScissorRect(void **);
extern s32 Gfx_GetDisplayListRemaining(void);
extern void Geo_RenderRootNode(u8 *node);
extern s32 ModelAnim_SetSpeed(u8 *object, s32 speed);
extern void func_8003F454(void *object, s32 r, s32 g, s32 b, u8 amount); // the model's material colour and amount
extern void func_80043500(u8 *state); // ModelPreview: rotation controls (off here) and the species' scale
extern u16 D_80094904; // the model frame counter (GeoRender_AdvanceFrameCounter): animations step once per new value
extern s16 D_80129078; // the species effects' clock (func_80070860, once per model drawn)
extern void Port_GuRandomSeed(unsigned int seed); // ultralib gu/random.c
extern unsigned int Port_GuRandomState(void);

typedef struct CardModel {
    const u8 *record;  // whose model it shows (a party row; another one's while transformed)
    u8 requested, loaded;
    s32 speed; // 16.16
    u32 random; // the card's own guRandom state (its species effects draw from it: Moltres's embers)
    u16 frame;  // its own model frame counter (D_80094904)
    s16 tick;   // its own species effect clock (D_80129078)
    void *layoutMemory;
    void *layout; // the preview scene's root
    SceneLoadContext load;
    ModelPreviewState preview;
} CardModel;

static CardModel *sCards[2][HU_SIDE_MAX];

#define VALID(s, i) ((s) >= 0 && (s) <= 1 && (i) >= 0 && (i) < HU_SIDE_MAX)

static void FreeCard(s32 s, s32 i) {
    CardModel *c = sCards[s][i];
    if (c == NULL) return;
    if (c->requested && !c->loaded) {
        func_800428F8(&c->load); // (wait for the worker: it writes into the buffer)
    }
    if (c->load.modelBuffers[0] != NULL) {
        Port_VForgetRange(c->load.modelBuffers[0], CARD_MODEL_BUFFER); // the model and animation blobs
        free(c->load.modelBuffers[0]);
    }
    free(c->layoutMemory);
    free(c);
    sCards[s][i] = NULL;
}

void PortEnh_CardModelsFree(void) {
    s32 s, i;
    for (s = 0; s < 2; s++) {
        for (i = 0; i < HU_SIDE_MAX; i++) {
            FreeCard(s, i);
        }
    }
}

// Asks the scene worker for `record`'s model (its form, shininess and nickname colour, as the previews show it).
void PortEnh_CardModelsLoad(s32 side, s32 card, const u8 *record) {
    CardModel *c;
    void *pool;
    if (!VALID(side, card) || record == NULL) return;
    if (sCards[side][card] != NULL && sCards[side][card]->record == record) return;
    FreeCard(side, card);
    c = calloc(1, sizeof(CardModel));
    if (c == NULL) return;
    sCards[side][card] = c;
    c->record = record;
    c->layoutMemory = malloc(CARD_LAYOUT_POOL);
    PokeIcon_InitLoadContext(&c->load, 1, CARD_MODEL_BUFFER);
    c->load.modelBuffers[0] = malloc(CARD_MODEL_BUFFER);
    if (c->layoutMemory == NULL || c->load.modelBuffers[0] == NULL) {
        FreeCard(side, card);
        return;
    }
    // the preview scene (func_80042BC0, in a pool of the card's own)
    pool = MainPool_InitState(c->layoutMemory, CARD_LAYOUT_POOL);
    D_80126F40 = NULL;
    c->layout = process_geo_layout((S1_MemoryBlock *)pool, &D_80094C64);
    c->preview.model = D_80126F40;
    if (c->layout == NULL || c->preview.model == NULL) {
        FreeCard(side, card);
        return;
    }
    c->preview.flags = 0; // no rotation controls, no turning, the model set when it has loaded (not at once)
    c->preview.clearColor = 1;
    c->preview.width = c->preview.height = PORT_ENH_CARD_CELL;
    c->preview.scale = 1.0f;
    c->preview.resource = &c->load;
    c->preview.layout = c->layout;
    func_80042B14(&c->preview.selection);
    c->requested = (u8)ModelPreview_SetSelection((u8 *)&c->preview, 1, (intptr_t)record, 1);
    c->speed = 0x10000;
    c->random = 174823885u + (u32)(side * HU_SIDE_MAX + card) * 2654435761u;
    if (Port_Enh_Log()) {
        fprintf(stderr, "[enh] card model: side %d card %d species %u requested %d\n", side, card, record[0],
                c->requested);
    }
}

s32 PortEnh_CardModelReady(s32 side, s32 card) {
    return VALID(side, card) && sCards[side][card] != NULL && sCards[side][card]->loaded &&
           Port_Enh_CardModelFramebuffer(side) > 0;
}

// The look (the spec's "Model"): idle (half speed when statused), held when frozen, not picked or fainted (then in
// grey), tinted with the status colour. (Stadium 2's fainting and sleeping animations are not used yet.)
static void SetLook(CardModel *c, const hu_card *card) {
    const hu_model_look look = hu_card_model_look(card, PORT_ENH_FAINT_FRAMES);
    hu_rgb tint = look.tint;
    f32 amount = look.tint_amount;
    s32 speed = (s32)(look.anim_speed * 0x10000);
    if (look.anim == HU_ANIM_FROZEN || look.anim == HU_ANIM_HOLD || look.anim == HU_ANIM_FAINT) speed = 0;
    if (look.anim == HU_ANIM_FAINT) {
        tint.r = tint.g = tint.b = 0x80;
        amount = 0.7f;
    }
    if (c->speed != speed) {
        ModelAnim_SetSpeed(c->preview.model, speed);
        c->speed = speed;
    }
    func_8003F454(c->preview.model, tint.r, tint.g, tint.b,
                  (u8)(amount <= 0.0f ? 0 : amount >= 1.0f ? 0xFF : (s32)(amount * 0xFF)));
}

static void SetFramebuffer(s32 fb) {
    gDPPipeSync(D_800D0510++);
    if (fb > 0) {
        gsSPSetFB(D_800D0510, fb);
    } else {
        gsSPResetFB(D_800D0510);
    }
    D_800D0510++;
}

void PortEnh_CardModelsDraw(const hu_side sides[2]) {
    s32 s, i;
    for (s = 0; s < 2; s++) {
        const s32 fb = Port_Enh_CardModelFramebuffer(s);
        s32 any = 0;
        // finished loads: the model and its idle animation set (ModelPreview_RefreshSelection; waits for the animation)
        for (i = 0; i < sides[s].count && i < HU_SIDE_MAX; i++) {
            CardModel *c = sCards[s][i];
            if (c != NULL && c->requested && !c->loaded && func_800427B8(&c->load)) {
                if (c->load.loadedModel != NULL) {
                    ModelPreview_RefreshSelection(&c->preview);
                    c->loaded = 1;
                    c->speed = 0x10000;
                    if (Port_Enh_Log()) fprintf(stderr, "[enh] card model: side %d card %d loaded\n", s, i);
                } else {
                    c->requested = 0; // (the worker found no model)
                }
            }
            any |= (c != NULL && c->loaded);
        }
        if (fb <= 0 || !any) continue;
        SetFramebuffer(fb);
        for (i = 0; i < sides[s].count && i < HU_SIDE_MAX; i++) {
            CardModel *c = sCards[s][i];
            S1_unk_D_86002F34_00C *camera;
            s32 left = i * PORT_ENH_CARD_CELL;
            if (c == NULL || !c->loaded) continue;
            // a model takes up to ~32 KB of the frame's display list: with less room left it is not drawn this frame
            // (its cell keeps the last picture)
            if (Gfx_GetDisplayListRemaining() < CARD_MODEL_DL_ROOM) continue;
            SetLook(c, &sides[s].cards[i]);
            camera = ((S1_GraphNode *)c->layout)->unk_0C;
            GeoCamera_SetViewport(camera, left, 0, PORT_ENH_CARD_CELL, PORT_ENH_CARD_CELL);
            GeoCamera_SetPerspective(camera, 30.0f, 100.0f, 12800.0f);
            gDPPipeSync(D_800D0510++);
            gDPSetCycleType(D_800D0510++, G_CYC_FILL);
            gDPSetRenderMode(D_800D0510++, G_RM_NOOP, G_RM_NOOP2);
            gDPSetScissor(D_800D0510++, G_SC_NON_INTERLACE, left, 0, left + PORT_ENH_CARD_CELL, PORT_ENH_CARD_CELL);
            gDPSetFillColor(D_800D0510++,
                            (GPACK_RGBA5551(0x30, 0x3C, 0x60, 1) << 16) | GPACK_RGBA5551(0x30, 0x3C, 0x60, 1));
            gDPFillRectangle(D_800D0510++, left, 0, left + PORT_ENH_CARD_CELL - 1, PORT_ENH_CARD_CELL - 1);
            gDPPipeSync(D_800D0510++);
            gDPSetCycleType(D_800D0510++, G_CYC_1CYCLE);
            func_80043500((u8 *)&c->preview); // (the species' scale)
            // The battle's own models must look and move as without the cards: the cards run on their own frame
            // counter and effect clock (the battle's texture animations, the wing flames, are timed by both), and the
            // model callback library's species effects draw from a guRandom state of their own (the battle's
            // effects and the random team rolls draw from the game's).
            {
                const unsigned int random = Port_GuRandomState();
                const u16 frame = D_80094904;
                const s16 tick = D_80129078;
                Port_GuRandomSeed(c->random);
                D_80094904 = ++c->frame;
                D_80129078 = c->tick;
                Geo_RenderRootNode(c->layout);
                c->random = Port_GuRandomState();
                c->tick = D_80129078;
                D_80129078 = tick;
                D_80094904 = frame;
                Port_GuRandomSeed(random);
            }
        }
        SetFramebuffer(0);
    }
    Gfx_ApplyScissorRect((void **)&D_800D0510); // the game's own scissor again
}
