#ifndef _3EA20_H_
#define _3EA20_H_

#include "global.h"
#include "geo.h"


s32 ModelAnim_SetSpeed(void *arg0, s32 arg1);
void ModelAnim_SetFrame(void *arg0, s16 value);
s32 ModelAnim_IsFinished(void *arg0);
void ModelAnim_SetEventFrame(void *arg0, s16 value);
void func_8003EF60(void *arg0);
void func_8003EF70(void *arg0);
s32 ModelAnim_IsEventTrackDone(void *arg0);

#endif // _3EA20_H_
