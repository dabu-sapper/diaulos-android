#include "global.h"
#include "DiaulosPort.h"


// The fragment's private copy of libultra's osAiSetNextBuffer (same body, including the
// 8 KB-boundary hardware bug workaround), without the __osAiDeviceBusy check.
s32 func_8150DFA0(void* bufPtr, u32 size) {
    static u8 hdwrBugFlag = FALSE; // set when the previous buffer ended on an 8 KB boundary
    char* bptr;
    s32 status;

    bptr = bufPtr;

    if (hdwrBugFlag) {
        bptr = (char*)bufPtr - 0x2000;
    }

    if ((((uintptr_t)bufPtr + size) & 0x1FFF) == 0) {
        hdwrBugFlag = TRUE;
    } else {
        hdwrBugFlag = FALSE;
    }

    // PORT: the audio interface is the host's Game Boy sound output (src/port/gb_audio_out.cpp); the FIFO never fills
    (void)bptr;
    (void)status;
    Port_GbAudioSubmit(bufPtr, size);
    return 0;
}
