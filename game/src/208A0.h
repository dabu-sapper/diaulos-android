#ifndef _208A0_H_
#define _208A0_H_

#include "global.h"


/* Function prototypes */
#include "audio_stream.h"
void AudioStream_OpenChannel(AudioStream *stream, s32 devAddr, S1_unk_D_800FCED8_190 readFunc);
void func_8001FD50(AudioStream *stream);                  // AudioStream_RefillAndDecode
u32 func_8001FFB0(AudioStream *stream, u32 count);         // AudioStream_ConsumeSamples
void func_80020018(AudioStream *stream);                   // AudioStream_MarkLoaded
void func_80020038(AudioStream *stream);                   // AudioStream_Abort

#endif // _208A0_H_
