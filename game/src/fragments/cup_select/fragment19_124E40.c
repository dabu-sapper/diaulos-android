#include "global.h"
#include "fragment19.h"
#include "44E70.h"
#include "audio_cue_dispatch.h"
#include "38A00.h"
#include "3A00.h"
#include "3D630.h"
#include "3FBE0.h"
#include "3280.h"
#include "4CC20.h"
#include "geo.h"


void func_82303D60(Vec2s *arg0, Vec2s *arg1, Vec2s *arg2) { arg0->x = arg1->x + arg2->x; arg0->y = arg1->y + arg2->y; }

s32 func_82303D84(u32 arg0) {
    s32 value = arg0 % 45;
    s32 result;

    if (value < 5) {
        result = value * 255 / 5;
    } else if (value < 10) {
        result = 255;
    } else if (value < 40) {
        result = 255 - (value * 255 - 2550) / 30;
    } else {
        result = 0;
    }
    return result;
}

extern f32 (*D_8160BD18)(f32);
extern f32 (*D_8160BD1C)(f32);
void func_82303E14(Rec_823053A8 *arg0) {
    s32 pad; // FAKE
    f32 ratio;
    f32 cos_ratio;

    switch (arg0->state) {
    case 1: {
        s32 max = D_82305C10;
        arg0->timer += 1;
        if (arg0->timer < max) {
            ratio = (f32)arg0->timer / (f32)max;
            cos_ratio = D_8160BD18(ratio);
            arg0->offset.x = (s16)(s32)(((f32)arg0->slideFrom.x - (f32)arg0->slideFrom.x * cos_ratio) + (D_8160BD18(ratio) * (f32)arg0->slideFrom.x < (f32)arg0->slideFrom.x ? 0.5f : -0.5f));
            cos_ratio = D_8160BD1C(ratio);
            arg0->offset.y = (s16)(s32)(((f32)arg0->slideFrom.y - (f32)arg0->slideFrom.y * cos_ratio) + (D_8160BD1C(ratio) * (f32)arg0->slideFrom.y < (f32)arg0->slideFrom.y ? 0.5f : -0.5f));
        } else {
            arg0->state = 2;
            arg0->offset.x = 0;
            arg0->offset.y = 0;
            if (arg0->index != 0) {
                func_800226C0(0xB0);
            }
        }
        break;
    }
    case 3: {
        s32 max = D_82305C14;
        arg0->timer += 1;
        if (arg0->timer < max) {
            ratio = (f32)arg0->timer / (f32)max;
            cos_ratio = D_8160BD18(ratio);
            arg0->offset.x = (s16)(s32)((f32)arg0->slideFrom.x * cos_ratio + (0.0f < (f32)arg0->slideFrom.x * D_8160BD18(ratio) ? 0.5f : -0.5f));
            cos_ratio = D_8160BD1C(ratio);
            arg0->offset.y = (s16)(s32)((f32)arg0->slideFrom.y * cos_ratio + (0.0f < (f32)arg0->slideFrom.y * D_8160BD1C(ratio) ? 0.5f : -0.5f));
        } else {
            arg0->state = 0;
            arg0->offset.x = 0;
            arg0->offset.y = 0;
        }
        break;
    }
    case 4: {
        s32 max = D_82305C18;
        arg0->timer += 1;
        if (arg0->timer < max) {
            ratio = (f32)arg0->timer / (f32)max;
            cos_ratio = D_8160BD18(ratio);
            arg0->offset.x = (s16)(s32)((f32)arg0->slideTo.x * cos_ratio + (0.0f < (f32)arg0->slideTo.x * D_8160BD18(ratio) ? 0.5f : -0.5f));
            cos_ratio = D_8160BD1C(ratio);
            arg0->offset.y = (s16)(s32)((f32)arg0->slideTo.y * cos_ratio + (0.0f < (f32)arg0->slideTo.y * D_8160BD1C(ratio) ? 0.5f : -0.5f));
        } else {
            arg0->state = 0;
            arg0->offset.x = arg0->slideTo.x;
            arg0->offset.y = arg0->slideTo.y;
        }
        break;
    }
    case 0:
    case 2:
        break;
    }
}


/* mkdraft:func_82304260 begin */
extern Vec3f *Vec3f_SetComponentsDuplicate(Vec3f *arg0, f32 x, f32 y, f32 z); // PORT: as defined in src/36300.c


s32 func_82304260(s32 arg0, S1_unk_D_86002F58_004_000 *arg1) {
    u8 padding[0xC]; /* FAKE: only claims stack so the frame is 0x50; without it the frame is 0x48 and the score is 27 */
    s32 index;
    Rec_823053A8 *record;
    Vec2s result;
    f32 scale;
    Vec2s *result_dst = &D_82306AF4;

    index = (s32)(intptr_t)arg1->unk_000.unk_14;
    switch (arg0) {
    case 0:
        gCupSelectBanners.banners[index].rotZ = 0;
        break;
    case 2:
        record = &gCupSelectBanners.banners[index];
        func_82303E14(record);
        if (record->state != 0) {
            /* Index-dependent alpha written to arg1->materialAlpha (+0x1D). */
            if (index < gCupSelectBanners.count) {
                arg1->materialAlpha = 0xFF;
            } else {
                arg1->materialAlpha = 0x80;
            }
            /* func_82303D60 sums two Vec2s near the end of the record. */
            func_82303D60(&result, &record->offset, &record->pos);
            /* Screen position: 320/240 is the screen centre, -579 the fixed depth. */
            Vec3f_SetComponentsDuplicate( (void *)&arg1->unk_024,
                                         (f32)result.x - 320.0f,
                                         240.0f - (f32)result.y,
                                         -579.0f);
            arg1->unk_01E.z = record->rotZ;
            if (func_82301428() != index) {
                scale = 1.0f;
            } else {
                /* Only the entry func_82301428 reports as current updates D_82306AF4. */
                scale = 1.05f;
                *result_dst = result;
            }
            Vec3f_SetComponentsDuplicate( (void *)&arg1->unk_030, scale, scale, scale);
        }
        break;
    }
    return 0;
}
/* mkdraft:func_82304260 end */

/* mkdraft:func_823043D8 begin */
extern Vec3f *Vec3f_SetComponentsDuplicate(Vec3f *arg0, f32 x, f32 y, f32 z); // PORT: as defined in src/36300.c
// The return type must also be applied to the file-scope declaration at
// fragment19_124E40.c:30; Vec3f_SetComponentsDuplicate returns its first argument.


s32 func_823043D8(s32 arg0, S1_unk_D_86002F58_004_000 *arg1) {
    s32 selected_index = (s32)(intptr_t)arg1->unk_000.unk_14;
    s32 current_index;
    Rec_823053A8 *entry;
    Vec2s position;
    f32 scale;
    u16 *counter = &D_82306AEC;

    entry = &gCupSelectBanners.banners[selected_index];
    if ((arg0 != 0) && (arg0 == 2)) {
        if (selected_index == 0) {
            (*counter) += 1;
        }
        if (entry->state != 0) {
            if (selected_index < gCupSelectBanners.count) {
                arg1->materialAlpha = 0xFF;
            } else {
                arg1->materialAlpha = 0x80;
            }
            func_82303D60(&position, &entry->offset, &entry->pos);
            Vec3f_SetComponentsDuplicate((void *)&arg1->unk_024, (f32)position.x - 320.0f, 240.0f - (f32)position.y, -579.0f);
            arg1->unk_01E.z = entry->rotZ;
            current_index = func_82301428();
            if (current_index != selected_index) {
                scale = 1.0f;
            } else {
                scale = 1.05f;
            }
            Vec3f_SetComponentsDuplicate((void *)&arg1->unk_030, scale, scale, scale);
        }
    }
    return 0;
}
/* mkdraft:func_823043D8 end */

extern Vec3f *Vec3f_SetComponentsDuplicate(Vec3f *arg0, f32 x, f32 y, f32 z); // PORT: as defined in src/36300.c
extern Vec2s D_82306AF0;
extern Vec2s D_82306AF4;
extern void func_82303D60(Vec2s *arg0, Vec2s *arg1, Vec2s *arg2);
s32 func_82304520(s32 arg0, S1_unk_D_86002F58_004_000 *arg1) {
    u8 padding[0x14];
    Vec2s sp20;
    s32 temp_v0;

    temp_v0 = func_82301428();
    if ((arg0 != 0) && (arg0 == 2) && (gCupSelectBanners.banners[temp_v0].state != 0)) {
        func_82303D60(&sp20, &D_82306AF0, &D_82306AF4);
        Vec3f_SetComponentsDuplicate( (void *)&arg1->unk_024,
                                      (f32)sp20.x - 320.0f,
                                      240.0f - (f32)sp20.y,
                                      -579.0f);
        Vec3f_SetComponentsDuplicate( (void *)&arg1->unk_030, 1.1f, 1.1f, 1.1f);
    }
    return 0;
}

// PORT: Gfx_AllocDisplayList is declared in port_types.h
extern void func_800459AC(u8 *, s32, s32, u32, u32, s32, s32, s32, s32, s32, s32, s32, s32);
#define gDPPrim2(pkt, m, l, r, g, b, a) { Gfx *_g = (Gfx *)(pkt); _g->words.w0 = (_SHIFTL(G_SETPRIMCOLOR, 24, 8) | _SHIFTL(m, 8, 8) | _SHIFTL(l, 0, 8)); _g->words.w1 = (_SHIFTL(g, 16, 8) | _SHIFTL(b, 8, 8) | _SHIFTL(r, 24, 8) | _SHIFTL(a, 0, 8)); }
#define gDPEnv2(pkt, r, g, b, a) { Gfx *_g = (Gfx *)(pkt); _g->words.w0 = _SHIFTL(G_SETENVCOLOR, 24, 8); _g->words.w1 = (unsigned int)(_SHIFTL(g, 16, 8) | _SHIFTL(b, 8, 8) | _SHIFTL(r, 24, 8) | _SHIFTL(a, 0, 8)); }


void func_82304608(s32 x, s32 y, void *texture, u8 *colorTop, u8 *colorBottom, s32 alpha) {
    s32 width;
    Vtx *vertices;
    s32 rows_per_chunk;
    s32 chunk_count;
    s32 remaining_height;
    u8 *chunk;
    s32 i;
    s32 chunk_height;
    s16 dy;
    s32 right_edge;
    u8 *base;

    width = ((TextureRenderHeader *) texture)->width;
    remaining_height = ((TextureRenderHeader *) texture)->height;
    rows_per_chunk = func_80046540(width, 0x1000);
    chunk_count = func_800464F8(remaining_height, rows_per_chunk);
    vertices = Gfx_AllocDisplayList((chunk_count * 4) * (sizeof(Vtx)));
    base = func_8004CA60(texture);
    if (vertices != 0) {
        gSPDisplayList(D_800D0510++, D_82305C20);
        gDPPrim2(D_800D0510++, 0, 0, ((u8 *) colorTop)[0], ((u8 *) colorTop)[1], ((u8 *) colorTop)[2], 0xFF);
        gDPEnv2(D_800D0510++, ((u8 *) colorBottom)[0], ((u8 *) colorBottom)[1], ((u8 *) colorBottom)[2],
                alpha);
        for (i = 0; i < chunk_count; i++) {
            chunk_height = (remaining_height < rows_per_chunk) ? (remaining_height) : (rows_per_chunk);
            right_edge = x + width;
            chunk = base + (i * (width * rows_per_chunk));
            dy = y - chunk_height;
            Gfx_SetVertexAttributes(vertices, (s16) x, (s16) y, 0, 0, 0, 0xFF, 0xFF, 0xFF, 0xFF);
            Gfx_SetVertexAttributes(vertices + 1, (s16) x, (s16) dy, 0, 0, (s16) (chunk_height << 5), 0xFF, 0xFF,
                                    0xFF, 0xFF);
            Gfx_SetVertexAttributes(vertices + 2, (s16) right_edge, (s16) dy, 0, (s16) (width << 5),
                                    (s16) (chunk_height << 5), 0xFF, 0xFF, 0xFF, 0xFF);
            Gfx_SetVertexAttributes(vertices + 3, (s16) right_edge, (s16) y, 0, (s16) (width << 5), 0, 0xFF, 0xFF,
                                    0xFF, 0xFF);
            func_800459AC(chunk, ((TextureRenderHeader *) texture)->format, ((TextureRenderHeader *) texture)->size,
                          width, chunk_height, 1, 0, 2, 2, 0, 0, 0, 0);
            gSPVertex(D_800D0510++, vertices, 4, 0);
            gSP2Triangles(D_800D0510++, 0, 1, 2, 0, 0, 2, 3, 0);
            remaining_height = remaining_height - chunk_height;
            y -= chunk_height;
            vertices += 4;
        }
    }
}

/* mkdraft:func_823049A8 begin */
extern u8 D_82305BC0[];
extern u8 D_82305BD0[];
extern u8 D_82305BE8[];
extern u8 D_82305C08[];
extern u16 D_82306AEC;

extern s32 func_82301428(void);
extern s32 func_82303D84(u32);
extern void func_82304608(s32, s32, void *, u8 *, u8 *, s32);
extern void func_8003CD84(void);

// PORT: func_8004C990 is declared in port_types.h
extern void GeoRender_ApplyMaterialState(void);


s32 func_823049A8(s32 arg0, s32 arg1) {
    s32 palette_index;
    s32 blend;
    u8 *target_color;
    u8 color[3];
    u8 shade[3];
    u8 *palette;
    void *sprite;
    // FAKE: unused; IDO places color[3]/shade[3] at 0x40/0x3C only in a 0x50 frame. Score without this line: 196.
    u8 padding[12];

    if ((arg0 != 0) && (arg0 == 5)) {
        palette_index = (s32)(intptr_t)D_8009491C->unk_000.unk_14;
        if (func_82301428() != palette_index) {
            blend = 0;
        } else {
            blend = func_82303D84(D_82306AEC);
        }
        if (gCupSelectBanners.style == 1) {
            palette = D_82305BC0 + palette_index * 3;
            target_color = D_82305BD0;
        } else {
            palette = D_82305BE8 + palette_index * 3;
            target_color = D_82305C08;
        }
        color[0] = palette[0] + ((target_color[0] - palette[0]) * blend) / 0xFF;
        color[1] = palette[1] + ((target_color[1] - palette[1]) * blend) / 0xFF;
        color[2] = palette[2] + ((target_color[2] - palette[2]) * blend) / 0xFF;
        shade[0] = (target_color[3] * blend) / 0xFF;
        shade[1] = (target_color[4] * blend) / 0xFF;
        shade[2] = (target_color[5] * blend) / 0xFF;
        sprite = func_8004C990(0x49, 2);
        func_82304608(-((s32)((TextureRenderHeader *)sprite)->width / 2),
                      (s32)((TextureRenderHeader *)sprite)->height / 2,
                      sprite, color, shade, D_8009491C->materialAlpha);
        GeoRender_ApplyMaterialState();
    }
    return 0;
}
/* mkdraft:func_823049A8 end */

/* mkdraft:func_82304C88 begin */
extern u8 D_82305BCC[];
extern u8 D_82305BF4[];
extern u8 D_82305BD0[];
extern u8 D_82305C08[];
extern u16 D_82306AEC;
extern s32 func_82301428(void);
extern s32 func_82303D84(u32);
extern void func_82304608(s32, s32, void *, u8 *, u8 *, s32);

s32 func_82304C88(s32 arg0, s32 arg1) {
    s32 sp4C;
    // FAKE: never read or written; occupies the two 4-byte slots that move sp4C from 0x44 to 0x4C and grow the frame to 0x50. Score without both: 42.
    s32 pad0;
    s32 pad1;
    s32 weight;
    u8 *prim;
    u8 *env;
    s32 max;
    u16 *coords;
    u8 sp2C[4];
    u8 sp28[4];

    if ((arg0 != 0) && (arg0 == 5)) {
        sp4C = (s32)(intptr_t)D_8009491C->unk_000.unk_14;
        if (func_82301428() != sp4C) {
            weight = 0;
        } else {
            weight = func_82303D84(D_82306AEC);
        }
        if (gCupSelectBanners.style == 1) {
            prim = D_82305BCC;
            env = D_82305BD0;
        } else {
            prim = D_82305BF4;
            env = D_82305C08;
        }
        max = 255;
        coords = gCupSelectBanners.banners[sp4C].texture;
        sp2C[0] = prim[0] + (env[0] - prim[0]) * weight / max;
        sp2C[1] = prim[1] + (env[1] - prim[1]) * weight / max;
        sp2C[2] = prim[2] + (env[2] - prim[2]) * weight / max;
        sp28[0] = env[3] * weight / max;
        sp28[1] = env[4] * weight / max;
        sp28[2] = env[5] * weight / max;
        func_82304608(-((s32)((TextureRenderHeader *)coords)->width / 2), (s32)((TextureRenderHeader *)coords)->height / 2 - 7,
                      coords, sp2C, sp28, D_8009491C->materialAlpha);
        GeoRender_ApplyMaterialState();
    }
    return 0;
}
/* mkdraft:func_82304C88 end */

/* mkdraft:func_82304F5C begin */
// PORT: Gfx_AllocDisplayList is declared in port_types.h
extern void func_800459AC(u8 *, s32, s32, u32, u32, s32, s32, s32, s32, s32, s32, s32, s32);
// Texture data begins after this eight-byte header; same layout as TextureRenderHeader
// in src/4CC20.c.
//@src/4CC20.c


// The retail words carry alpha in the low byte and pack the colour bytes as g, b, r;
// PR/gbi.h's gDPSetPrimColor and gDPSetEnvColor use r, g, b, a instead.
#define gDPSetPrimColor2(pkt, m, l, r, g, b, a) { Gfx *_g = (Gfx *)(pkt); _g->words.w0 = (_SHIFTL(G_SETPRIMCOLOR, 24, 8) | _SHIFTL(m, 8, 8) | _SHIFTL(l, 0, 8)); _g->words.w1 = (_SHIFTL(g, 16, 8) | _SHIFTL(b, 8, 8) | _SHIFTL(r, 24, 8) | _SHIFTL(a, 0, 8)); }
#define gDPSetEnvColor2(pkt, r, g, b, a) { Gfx *_g = (Gfx *)(pkt); _g->words.w0 = _SHIFTL(G_SETENVCOLOR, 24, 8); _g->words.w1 = (unsigned int)(_SHIFTL(g, 16, 8) | _SHIFTL(b, 8, 8) | _SHIFTL(r, 24, 8) | _SHIFTL(a, 0, 8)); }

// Draws a width x height texture at (x, y) as horizontal strips. func_80046540 returns
// how many even rows of this width fit in one 0x1000-texel TMEM tile, and func_800464F8
// rounds the height up to that strip size, so a tall texture is drawn as one four-vertex
// quad per strip with that strip's pixels uploaded by func_800459AC.
//
// The parameters are void * to agree with this file's forward declaration of
// func_82304F5C; the texture header is reached through casts rather than through a
// typed local copy, because an extra local shifts the frame from 0xC8 to 0xCC bytes.

void func_82304F5C(s32 x, s32 y, void *texture, void *colorTop, void *colorBottom, s32 alpha) {
    s32 width;
    Vtx *vertices;
    s32 rows_per_chunk;
    s32 chunk_count;
    s32 remaining_height;
    u8 *chunk;
    s32 i;
    s32 chunk_height;
    s16 dy;
    s32 right_edge;
    u8 *base;

    width = ((TextureRenderHeader *) texture)->width;
    remaining_height = ((TextureRenderHeader *) texture)->height;
    rows_per_chunk = func_80046540(width, 0x1000);
    chunk_count = func_800464F8(remaining_height, rows_per_chunk);
    vertices = Gfx_AllocDisplayList((chunk_count * 4) * (sizeof(Vtx)));
    base = func_8004CA60(texture);
    if (vertices != 0) {
        gSPDisplayList(D_800D0510++, D_82305C40);
        gDPSetPrimColor2(D_800D0510++, 0, 0, ((u8 *) colorTop)[0], ((u8 *) colorTop)[1], ((u8 *) colorTop)[2], 0xFF);
        gDPSetEnvColor2(D_800D0510++, ((u8 *) colorBottom)[0], ((u8 *) colorBottom)[1], ((u8 *) colorBottom)[2],
                        alpha);
        for (i = 0; i < chunk_count; i++) {
            chunk_height = (remaining_height < rows_per_chunk) ? (remaining_height) : (rows_per_chunk);
            // Right edge of the strip quad. Kept as a named s32: writing x + width inline
            // in the two vertex calls that use it changes the register allocation.
            right_edge = x + width;
            chunk = base + (i * (width * rows_per_chunk));
            dy = y - chunk_height;
            Gfx_SetVertexAttributes(vertices, (s16) x, (s16) y, 0, 0, 0, 0xFF, 0xFF, 0xFF, 0xFF);
            Gfx_SetVertexAttributes(vertices + 1, (s16) x, (s16) dy, 0, 0, (s16) (chunk_height << 5), 0xFF, 0xFF,
                                    0xFF, 0xFF);
            Gfx_SetVertexAttributes(vertices + 2, (s16) right_edge, (s16) dy, 0, (s16) (width << 5),
                                    (s16) (chunk_height << 5), 0xFF, 0xFF, 0xFF, 0xFF);
            Gfx_SetVertexAttributes(vertices + 3, (s16) right_edge, (s16) y, 0, (s16) (width << 5), 0, 0xFF, 0xFF,
                                    0xFF, 0xFF);
            func_800459AC(chunk, ((TextureRenderHeader *) texture)->format, ((TextureRenderHeader *) texture)->size,
                          width, chunk_height, 1, 0, 2, 2, 0, 0, 0, 0);
            gSPVertex(D_800D0510++, vertices, 4, 0);
            gSP2Triangles(D_800D0510++, 0, 1, 2, 0, 0, 2, 3, 0);
            remaining_height = remaining_height - chunk_height;
            y -= chunk_height;
            vertices += 4;
        }
    }
}
/* mkdraft:func_82304F5C end */

s32 func_823052FC(s32 arg0, s32 arg1) {
    u8 *var_a3;
    s32 temp_v1;
    u16 *coords;

    if ((arg0 != 0) && (arg0 == 5)) {
        temp_v1 = func_82303D84(D_82306AEC);
        if (gCupSelectBanners.style == 1) {
            var_a3 = D_82305BD0;
        } else {
            var_a3 = D_82305C08;
        }
        coords = (u16 *)D_82306AE8;
        func_82304F5C(-((s32)((TextureRenderHeader *)coords)->width / 2), (s32)((TextureRenderHeader *)coords)->height / 2,
                      coords, var_a3, var_a3 + 3, temp_v1);
        GeoRender_ApplyMaterialState();
    }
    return 0;
}

// PORT: main_pool_get_available is declared in main_pool.h
// PORT: MainPool_AllocState is declared in main_pool.h
// PORT: MainPool_FinalizeAllocation is declared in main_pool.h
extern void *process_geo_layout(void *, void *);
// PORT: func_8003F018 is declared in port_types.h
extern void func_80037E3C(S1_GraphNode* arg0, S1_func_D_86002F34_000_010 arg1, void* arg2); // PORT: as defined in src/38A00.c
extern void *func_80040E80(void *, void *);
extern void func_80037E3C(S1_GraphNode* arg0, S1_func_D_86002F34_000_010 arg1, void* arg2); // PORT: as defined in src/38A00.c
extern u8 D_82305C70[];
extern u8 D_82305CA4[];
extern u8 D_82305CD8[];
extern s16 D_82305BB0[][2];
extern s16 D_82305BD8[][2];
extern u16 D_82306AEC;
extern u8 *D_82306AE8;

// PORT: C-owned host objects (N64 D_82306AF8..D_82306DD4 and D_82306980; the models are host-sized).
F19BannerState gCupSelectBanners;
// The cursor ball model (geo layout D_82305CD8, callback func_82304520).
static S1_unk_D_86002F58_004_000 sCursorBall;

void func_823053A8(void) {
    u8 *pool;
    void *sp4C;
    void *sp48;
    void *sp44;
    s32 i;
    Rec_823053A8 *rec;
    s16 *bb;
    void *f1;
    void *f2;

    _bzero(&gCupSelectBanners, sizeof(gCupSelectBanners));
    gCupSelectBanners.state = 0;
    gCupSelectBanners.style = 0;
    pool = MainPool_AllocState(main_pool_get_available(), 0);
    sp4C = process_geo_layout(pool, D_82305C70);
    sp48 = process_geo_layout(pool, D_82305CA4);
    sp44 = process_geo_layout(pool, D_82305CD8);
    MainPool_FinalizeAllocation(pool);
    for (i = 0; i < 4; i++) {
        bb = D_82305BB0[i];
        f1 = func_82304260;
        f2 = func_823043D8;
        rec = &gCupSelectBanners.banners[i];
        func_8003F018(&rec->obj);
        func_80037E3C((S1_GraphNode *)&rec->obj, f1, (void *)(intptr_t)i);
        func_8003F114((u8 *)&rec->obj, 0, -1, sp4C);
        func_8003F018(&rec->obj2);
        func_80037E3C((S1_GraphNode *)&rec->obj2, f2, (void *)(intptr_t)i);
        func_8003F114((u8 *)&rec->obj2, 0, -1, sp48);
        rec->texture = func_8004C990(bb[0], bb[1]);
        rec->state = 0;
        rec->unk_2D8 = 0;
        rec->index = i;
        rec->offset.x = 0x280;
        rec->offset.y = -0x1E0;
        rec->pos.x = D_82305BD8[i][0];
        rec->pos.y = D_82305BD8[i][1];
        rec->slideFrom.x = 0x280;
        rec->slideFrom.y = -0x1E0;
        rec->slideTo.x = -0x280;
        if ((i & 1) == 0) {
            rec->slideTo.y = -0x1E0;
        } else {
            rec->slideTo.x = 0x280;
            rec->slideTo.y = 0x1E0;
        }
    }
    D_82306AEC = 0;
    func_8003F018(&sCursorBall);
    func_80037E3C((S1_GraphNode *)&sCursorBall, (S1_func_D_86002F34_000_010)func_82304520, NULL);
    func_8003F114((u8 *)&sCursorBall, 0, -1, sp44);
    D_82306AE8 = func_8004C990(0x49, 0);
}

// Starts the banners' slide-in one after another (every D_82305C60 frames); state 2 once all are shown.
void func_823055DC(F19BannerState *arg0) {
    s32 shown;
    s32 i;
    s32 done = 1;

    arg0->timer++;
    shown = arg0->timer / D_82305C60;
    for (i = 0; i < 4; i++) {
        Rec_823053A8 *banner = &arg0->banners[i];
        if (i <= shown && banner->state == 0) {
            banner->state = 1;
            banner->timer = 0;
            func_800226C0(0xAF);
        }
        if (banner->state != 2) {
            done = 0;
        }
    }
    if (done) {
        arg0->state = 2;
        arg0->timer = 0;
    }
}

// Starts the banners' slide-out from the last one back (every D_82305C64 frames); state 0 once all are gone.
void func_8230570C(F19BannerState *arg0) {
    s32 first;
    s32 i;
    s32 done = 1;

    arg0->timer++;
    first = 3 - arg0->timer / D_82305C64;
    for (i = 0; i < 4; i++) {
        Rec_823053A8 *banner = &arg0->banners[i];
        if (i >= first && banner->state == 2) {
            banner->state = 3;
            banner->timer = 0;
            func_800226C0(0xB1);
        }
        if (banner->state != 0) {
            done = 0;
        }
    }
    if (done) {
        arg0->state = 0;
        arg0->timer = 0;
    }
}

// Moves every shown banner to its place (state 4); the sound plays for banner 0.
void func_8230583C(F19BannerState *arg0) {
    s32 i;
    s32 done = 1;

    arg0->timer++;
    for (i = 0; i < 4; i++) {
        Rec_823053A8 *banner = &arg0->banners[i];
        if (banner->state == 2) {
            banner->state = 4;
            banner->timer = 0;
            if (banner->index == 0) {
                func_800226C0(0xB2);
            }
        }
        if (banner->state != 0) {
            done = 0;
        }
    }
    if (done) {
        arg0->state = 0;
        arg0->timer = 0;
    }
}

void func_82305914(void) {
    switch (gCupSelectBanners.state) {
    case 1:
        func_823055DC(&gCupSelectBanners);
        return;
    case 3:
        func_8230570C(&gCupSelectBanners);
        return;
    case 4:
        func_8230583C(&gCupSelectBanners);
        /* fallthrough */
    case 0:
        return;
    }
}

void func_82305988(u16 arg0, s32 arg1) {
    s16 *flag;
    s16 *state;
    flag = &gCupSelectBanners.state;
    state = &gCupSelectBanners.style;
    switch (arg0) {
    case 1:
        *state = 1;
        break;
    case 2:
        *state = 2;
        break;
    default:
        *flag = 0;
        break;
    }
    gCupSelectBanners.count = arg1;
}

void func_823059D4(void) {
    gCupSelectBanners.state = 1;
    gCupSelectBanners.timer = -1;
}

void func_823059F0(void) {
    gCupSelectBanners.state = 3;
    gCupSelectBanners.timer = -1;
}

void func_82305A0C(void) {
    gCupSelectBanners.state = 4;
    gCupSelectBanners.timer = -1;
}

s32 func_82305A28(void) {
    s32 result = 0;
    if (gCupSelectBanners.state == 2) result = 1;
    return result;
}

s32 func_82305A4C(void) {
    s32 result = 0;
    if (gCupSelectBanners.state == 0) result = 1;
    return result;
}
