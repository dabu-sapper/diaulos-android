#ifndef _4CC20_H_
#define _4CC20_H_

#include "global.h"


typedef struct TextureSelectionState {
    /* 0x00 */ s16 index;
    /* 0x02 */ s16 spacing;
    /* 0x04 */ u8* texture;
} TextureSelectionState;


/* Function prototypes */
void func_8004C020(void);
void func_8004C088(u8 *block, intptr_t arg); // PORT: host types, as in 4CC20.c
// PORT: func_8004C09C is declared in port_types.h
void func_8004C3A4(u8 *unused, intptr_t arg1); // PORT: host types, as in 4CC20.c
void func_8004C5E0(s8* output, s32 capacity, s8* input);
// PORT: func_8004C874 is declared in port_types.h
void * func_8004C8A0(void *arg0, s32 arg1, s32 arg2, s32 arg3);
s32 func_8004C8C0(u16 arg0);


// PORT: func_8004C3B0 is declared in port_types.h
// PORT: func_8004C3EC is declared in port_types.h
// PORT: func_8004C468 is declared in port_types.h
void* func_8004C7A0(void* destination, s32 capacity, s32 archiveId, s32 entryId);
s32 func_8004C948(s32 arg0);
s32 func_8004CA38(u8 *arg0);
s32 func_8004CA4C(u8 *arg0);
s32 func_8004CA74(u8 *arg0);
s32 func_8004CB7C(s32 arg0, s32 arg1, s32 arg2, s32 arg3, TextureRenderHeader *arg4, s32 arg5, s32 arg6, s32 arg7);
// PORT: func_8004D150 is declared in port_types.h
// PORT: func_8004D1C4 is declared in port_types.h
s32 func_8004D27C(u8 *arg0, s32 arg1, s32 arg2);
s32 func_8004D334(s32 archive, s32 entry);
void func_8004D40C(s32 arg0);
void func_8004D488(s32 x, s32 y, u8* text);
void func_8004D5B8(s32 x, s32 y, s32 alignment, const char* format, ...);
// PORT: func_8004D690 is declared in port_types.h
void *func_8004DDAC(s32 arg0); // PORT: returns a host pointer
void *func_8004DDF4(s32 arg0); // PORT: returns a host pointer
void *func_8004DE3C(void *arg0, s32 arg1); // PORT: arg0 is a pool state (was s32)
void func_8004DEF8(s32 arg0);
s32 WidgetTree_RunMessagePanelSilent(s32 arg0, s32 arg1);
u8* func_8004DF38(s32 pool, s32 id, s32 index);

// PORT: func_8004C54C is declared in port_types.h
// PORT: func_8004C990 is declared in port_types.h
u8 *func_8004CA60(u8 *arg0);
// PORT: func_8004D19C is declared in port_types.h
s32 func_8004D1FC(u8 *arg0);

#endif // _4CC20_H_
