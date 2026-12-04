#include "global.h"
#include "gb_tower_emulator.h"

// These still live in the fragment's asm data segment.
extern s32 D_8152C25C; // size in bytes of D_81535E50 to clear
extern s32 D_8152C260; // usable size of D_81535E50 for D_81535DC0

// PORT: the fragment's sound-output bss, C-owned: the heap and the buffer table hold host pointers (wider than on the
// N64), so the lifted 32-bit layout does not fit. func_8150DD20 cleared D_81535D90 up to D_81535E40 as one block.
u64 D_81535D90[6];
GbAudioHeap D_81535DC0;
GbAudioOutputConfig D_81535DD0;
volatile s32 D_81535E08; // frame count
s32 D_81535E10;
s32 D_81535E14; // buffer rendered most recently (0..2)
f32 D_81535E18;
s32 D_81535E1C; // video frame rate; divides the AI rate into samplesPerFrame
s16* D_81535E20[3]; // triple-buffered stereo output, 0xFC0 bytes each
s16 D_81535E2C[3]; // stereo sample pairs in each buffer
s16 D_81535E32;
u32 D_81535E34;
volatile u32 D_81535E3C;
u64 D_81535E40;
u64 D_81535E50[0x3100 / 8]; // arena for D_81535DC0 (D_8152C25C bytes)


// Like alHeapDBAlloc: carves a 16-byte aligned block and zeroes it. Returns 0 when the
// arena is full.
uintptr_t func_8150DC20(GbAudioHeap* heap, s32 size) { // PORT: addresses are uintptr_t (were u32)
    s32 aligned_size;
    uintptr_t allocation;
    uintptr_t cursor;

    aligned_size = ALIGN16(size);
    allocation = heap->cur;
    if ((heap->base + heap->len) >= (allocation + aligned_size)) {
        heap->cur += aligned_size;
        cursor = allocation;
        while (cursor < heap->cur) {
            *((u8*)cursor++) = 0;
        }
    } else {
        return 0;
    }
    heap->count++;
    return allocation;
}

// func_8150DC20 without the clear.
uintptr_t func_8150DCA0(GbAudioHeap* heap, s32 size) { // PORT: addresses are uintptr_t (were s32)
    uintptr_t allocation;
    u32 aligned_size;

    aligned_size = ALIGN16(size);
    allocation = heap->cur;
    if ((heap->base + heap->len) >= (heap->cur + aligned_size)) {
        heap->cur = aligned_size + allocation;
    } else {
        return 0;
    }
    heap->count++;
    return allocation;
}

// Like alHeapInit.
void func_8150DCF8(GbAudioHeap* heap, uintptr_t base, s32 len) { // PORT: base is an address
    heap->base = ALIGN16(base);
    heap->cur = ALIGN16(base);
    heap->len = (s32)(len - (base & 0xF));
    heap->count = 0;
}

// Clears the audio arena and state, sets the AI to 48 kHz, derives the per-frame sample
// budget from the TV type's frame rate and allocates the three output buffers.
void func_8150DD20(void) {
    u64* bss_cursor;
    s32 sample_index;
    u32 remaining;
    s16* buffer_cursor;
    s32 i;

    D_81535E3C = 0;
    for (i = 0; i < D_8152C25C / 8 && i < (s32)(sizeof(D_81535E50) / 8); i++) {
        D_81535E50[i] = 0;
    }
    // PORT: was a loop over the bytes from D_81535D90 to D_81535E40 (adjacent on the N64, separate host globals)
    bss_cursor = D_81535D90;
    remaining = sizeof(D_81535D90) / 8;
    while (remaining-- != 0) {
        *bss_cursor++ = 0;
    }
    bzero(&D_81535DC0, sizeof(D_81535DC0));
    bzero(&D_81535DD0, sizeof(D_81535DD0));
    D_81535E08 = 0;
    D_81535E10 = 0;
    D_81535E14 = 0;
    D_81535E18 = 0.0f;
    D_81535E1C = 0;
    bzero(D_81535E20, sizeof(D_81535E20));
    bzero(D_81535E2C, sizeof(D_81535E2C));
    D_81535E32 = 0;
    D_81535E34 = 0;
    D_81535E3C = 0;
    switch (osTvType) {
        case OS_TV_PAL:
            D_81535E18 = 20.03042f;
            D_81535E1C = 50;
            break;
        case OS_TV_MPAL:
            D_81535E18 = 16.546f;
            D_81535E1C = 60;
            break;
        case OS_TV_NTSC:
        default:
            D_81535E18 = 16.713f;
            D_81535E1C = 60;
            break;
    }
    D_81535DD0.frequency = 48000;
    D_81535DD0.actualFrequency = osAiSetFrequency(D_81535DD0.frequency);
    D_81535DD0.samplesPerFrame = (s16)(((D_81535DD0.frequency / D_81535E1C) + 0xF) & ~0xF);
    D_81535DD0.minSamplesPerFrame = (s16)(D_81535DD0.samplesPerFrame - 16);
    D_81535DD0.maxSamplesPerFrame = (s16)(D_81535DD0.samplesPerFrame + 16);
    // PORT: was a loop from D_81535E2C up to &D_81535E32 (the next symbol on the N64)
    for (i = 0; i < 3; i++) {
        D_81535E2C[i] = 160;
    }
    D_81535E08 = 0;
    D_81535E14 = 0;
    func_8150DCF8(&D_81535DC0, (uintptr_t)D_81535E50, D_8152C260);
    for (i = 0; i < 3; i++) {
        D_81535E20[i] = (s16*)func_8150DCA0(&D_81535DC0, 0xFC0);
        buffer_cursor = D_81535E20[i];
        for (sample_index = 0; sample_index != 0xFC0 / 2; sample_index++) {
            *buffer_cursor = 0;
            buffer_cursor++;
        }
    }
}
