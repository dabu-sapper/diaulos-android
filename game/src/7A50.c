#include "global.h"
#include "7A50.h"
#include "3280.h"


S1_unk_D_800A7440* GfxRect_SetBounds(S1_unk_D_800A7440* arg0, s16 x1, s16 y1, s16 x2, s16 y2) {
    if (x2 >= x1) {
        arg0->x1 = x1;
        arg0->y1 = x2;
    } else {
        arg0->x1 = x2;
        arg0->y1 = x1;
    }

    if (y2 >= y1) {
        arg0->x2 = y2;
        arg0->y2 = y1;
    } else {
        arg0->y2 = y2;
        arg0->x2 = y1;
    }

    return arg0;
}

extern S1_unk_D_80068BB0 *D_80087220;
extern S1_unk_D_800A7440 D_800D0530;
s32 GfxRect_ClipToScissor(S1_unk_D_800A7440 *arg0) {
    s32 ret = 0;
    if (D_80087220 != NULL) {
        if (arg0->x1 < D_800D0530.x1) arg0->x1 = D_800D0530.x1;
        if (D_800D0530.y1 < arg0->y1) arg0->y1 = D_800D0530.y1;
        if (arg0->y2 < D_800D0530.y2) arg0->y2 = D_800D0530.y2;
        if (D_800D0530.x2 < arg0->x2) arg0->x2 = D_800D0530.x2;
        ret = arg0->y1 >= arg0->x1 && arg0->x2 >= arg0->y2;
    }
    return ret;
}

void Gfx_SetScissorRect(Gfx **displayList, s16 x, s16 y, s16 width, s16 height) {
    Gfx *list;
    if (D_80087220 != 0) {
        list = *displayList;
        gDPPipeSync(list++);
        gDPSetScissor(list++, G_SC_NON_INTERLACE, x, y, x + width, y + height);
        *displayList = list;
        GfxRect_SetBounds(&D_800D0530, x, y, (x + width) - 1, (y + height) - 1);
    }
}

void Gfx_ApplyScissorRect(void **arg0) { Gfx *cmd; if (D_80087220 != 0) { cmd = *(Gfx **)arg0; gDPPipeSync(cmd++); gDPSetScissor(cmd++, G_SC_NON_INTERLACE, D_800D0530.x1, D_800D0530.y2, D_800D0530.y1 + 1, D_800D0530.x2 + 1); *arg0 = cmd; } }

void GfxImage_Initialize(GfxImage *arg0, s32 fmt, s32 size, s32 width, s32 height, uintptr_t img_p) { // PORT: img_p is a host address (was u32)
    arg0->fmt = fmt; arg0->size = size; arg0->width = width; arg0->height = height; arg0->img_p = (u8 *)((img_p + 0x3F) & ~0x3F); arg0->depth_p = NULL; }

// PORT: main_pool_alloc is declared in main_pool.h
void *func_800071A4(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4) { void *result; s32 bytes; u32 doubled; doubled = (arg2 * arg3) * 2; switch (arg1) { case 0: bytes = (arg2 * arg3 + 1) / 2; break; case 1: bytes = arg2 * arg3; break; case 2: bytes = doubled; break; case 3: bytes = arg2 * arg3 * 4; break; } result = main_pool_alloc(bytes + sizeof(GfxImage) + 0x40, arg4); if (result != NULL) GfxImage_Initialize(result, arg0, arg1, arg2, arg3, (uintptr_t)((u8 *)result + sizeof(GfxImage))); /* PORT: was (u32) */ return result; }
// PORT: the pixels start after the host GfxImage (0x18 bytes; the N64's is 0x10, hence its 0x10 and 0x50): with +0x10
// an image whose block sat 64-byte aligned had its pixels over its own depth_p

// PORT: typed through GfxImage (was a u32 store at +0xC, which on the host is the high half of img_p)
void GfxImage_AttachDepthBuffer(u8 *arg0, u8 *arg1) {
    GfxImage *image = (GfxImage *)arg0;
    GfxImage *depth = (GfxImage *)arg1;
    if (depth->size == 2) {
        if (depth->width == image->width) {
            if (depth->height == image->height) {
                image->depth_p = depth;
            }
        }
    }
}

void GfxImage_ResetCurrent(void) {
    D_80087220 = 0;
    GfxRect_SetBounds(&D_800D0530, 0, 0, 0, 0);
}

GfxImage *func_8000731C(void) { // PORT: a pointer (was s32)
    return (GfxImage *)D_80087220;
}

void GfxImage_SetRenderTarget(Gfx **displayList, GfxImage *image) {
    Gfx *list;
    list = *displayList;
    gDPPipeSync(list++);
    if (image->depth_p != 0) {
        gDPSetDepthSource(list++, G_ZS_PIXEL);
        gDPSetDepthImage(list++, PORT_PHYS((((GfxImage *)image->depth_p))->img_p));
    }
    gDPSetColorImage(list++, image->fmt, image->size, image->width, PORT_PHYS(image->img_p));
    D_80087220 = (S1_unk_D_80068BB0 *)image;
    Gfx_SetScissorRect(&list, 0, 0, image->width, image->height);
    *displayList = list;
}

void GfxImage_FillRectangle(Gfx **displayList, s32 x, s32 y, s32 width, s32 height, u16 color) {
    if (D_80087220 != 0) {
        Gfx *list = *displayList;
        gDPPipeSync(list++);
        gDPSetCycleType(list++, G_CYC_FILL);
        gDPSetRenderMode(list++, G_RM_NOOP, G_RM_NOOP2);
        if (((S1_unk_D_80068BB0 *)D_80087220)->depth_p != 0) {
            S1_unk_D_80068BB0 *depth = (S1_unk_D_80068BB0 *)((S1_unk_D_80068BB0 *)D_80087220)->depth_p;
            gDPSetColorImage(list++, depth->fmt, depth->size, depth->width, PORT_PHYS(depth->img_p));
            gDPSetFillColor(list++, 0xFFFCFFFC);
            gDPFillRectangle(list++, x, y, x + width - 1, y + height - 1);
            gDPPipeSync(list++);
            gDPSetColorImage(list++, ((S1_unk_D_80068BB0 *)D_80087220)->fmt, ((S1_unk_D_80068BB0 *)D_80087220)->size, ((S1_unk_D_80068BB0 *)D_80087220)->width, PORT_PHYS(((S1_unk_D_80068BB0 *)D_80087220)->img_p));
        }
        gDPPipeSync(list++);
        gDPSetFillColor(list++, (color << 16) | color);
        gDPFillRectangle(list++, x, y, x + width - 1, y + height - 1);
        *displayList = list;
    }
}

void GfxImage_ClearDepthRectangle(Gfx **displayList, s32 x, s32 y, s32 width, s32 height) {
    if (D_80087220 != 0 && D_80087220->depth_p != 0) {
        Gfx *list = *displayList;
        S1_unk_D_80068BB0 *depth = D_80087220->depth_p;
        gDPPipeSync(list++);
        gDPSetCycleType(list++, G_CYC_FILL);
        gDPSetRenderMode(list++, G_RM_NOOP, G_RM_NOOP2);
        gDPSetColorImage(list++, depth->fmt, depth->size, depth->width, PORT_PHYS(depth->img_p));
        gDPSetFillColor(list++, 0xFFFCFFFC);
        gDPFillRectangle(list++, x, y, x + width - 1, y + height - 1);
        gDPPipeSync(list++);
        gDPSetColorImage(list++, D_80087220->fmt, D_80087220->size, D_80087220->width, PORT_PHYS(D_80087220->img_p));
        *displayList = list;
    }
}

void GfxImage_FillCurrent(void *arg0, u16 arg1) {
    GfxImage_FillRectangle(arg0, 0, 0, (s32) (*(u16 *)((u8 *)(D_80087220) + (4))), (s32) (*(u16 *)((u8 *)(D_80087220) + (6))), (arg1 << 0x10) | arg1);
}
