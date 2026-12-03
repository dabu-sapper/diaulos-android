#ifndef _4420_H_
#define _4420_H_

#include "global.h"


typedef struct S1_JpegMarkerState4420 {
    u8 chromaSubsamplingMode;
    u8 hasRestartMarkers;
    u8 pad02[2];
    s16 width;
    s16 height;
    u8 *quantization_table;
    u8 *huffman_table;
    u8 *start_of_frame;
    u8 *start_of_scan;
} S1_JpegMarkerState4420;

typedef struct PresJpegHeader {
    /* 0x00 */ u32 magic[2]; // 'PRES', 'JPEG'
    /* 0x08 */ s32 dataOffset; // offset of the JPEG data from the header start
    /* 0x0C */ s32 outputSize; // decode buffer size before the 0x100 margin func_800040C4 adds
} PresJpegHeader;

typedef void (*S1_ret_func_80004454)(void);

// PORT: moved here from 4420.c so the scene loader (41B60.c) reads archives through it too
typedef struct S1_BinArchive S1_BinArchive;
struct S1_BinArchive {
    union {
        struct {
            /* 0x00 */ u16 flags; // bit0=preloaded-flat, bit1=lazy/two-pass load, bit2=arg3 variant, bit7=buffered load
            /* 0x02 */ u16 fragmentModuleId; // BinArchive_Open's arg3; Fragment_Register's arg0 for FRAGMENT-tagged files
        };
        s32 raw;
    };
    /* 0x04 */ u32 romStart; // BinArchive_Open's romStart, kept for on-demand file loads (PORT: a ROM offset)
    /* 0x08 */ u32 total_size;
    /* 0x0C */ u32 num_files;
};

typedef struct S1_JpegHuffmanTable S1_JpegHuffmanTable; // PORT: the struct is defined in 4420.c (the input buffer is a host pointer)

typedef struct S1_unk_func_80003680_sp27 S1_unk_func_80003680_sp27; // PORT: the struct is defined in 4420.c (the input buffer is a host pointer)

typedef struct S1_PERSSZP {
    /* 0x00 */ char magic[0x8];
    /* 0x08 */ u32 header_size;
    /* 0x0C */ u32 decompressed_size1;
    /* 0x10 */ u32 decompressed_size2;
    /* 0x14 */ u32 relocationCount;
} S1_PERSSZP;

struct S1_MainPoolBlock;
typedef void (*S1_AllocateFunc)(struct S1_MainPoolBlock *, u32);
typedef struct S1_MainPoolBlock S1_MainPoolBlock; // PORT: the struct is defined in 229E0.h

typedef struct S1_MainPoolState S1_MainPoolState; // PORT: the struct is defined in 229E0.h

typedef struct S1_Fragment S1_Fragment; // PORT: the struct is defined in 229E0.h

typedef struct S1_BinArchiveFile4420 {
    u32 offset;
    u32 size;
    u32 cachedPtr;
    u32 pad;
} S1_BinArchiveFile4420;

typedef struct { u32 offset; u32 size; s32 cachedPtr; u32 pad; } BinFile;

typedef struct { u32 raw0; u32 romStart; u32 total_size; u32 num_files; BinFile files[1]; } BinArchive;


/* Function prototypes */
void BinArchive_SwapHeaderAndTable(S1_BinArchive *a); // PORT: swaps a big-endian archive header and file table
u16 Jpeg_ReadBigEndianU16(const u8 *arg0);
void func_80003838(S1_JpegMarkerState4420 *arg0, u8 *arg1);
void func_800039C8(S1_UnkStruct80001380 *arg0, void *arg1);
void func_80003A78(u8 *arg0, u8 *arg1, u8 *arg2);
void Dma_InitializeCompletionQueue(void);
void Dma_ReadChunks(u8 *arg0, s32 arg1, s32 arg2, s32 arg3);
// PORT: func_80003E84 is declared in port_types.h
s32 func_80003F54(s32 arg0);
void Dma_CopyChunks(u8 *arg0, u8 *arg1, u8 *arg2);
s32 func_800040C4(u8 *arg0);
u8 *func_800040D0(void *pool, void *src, PresJpegHeader *file, s32 side); // PORT: host types, as in 4420.c
u8 *func_800041E4(void *arg0, u8 *arg1, u8 *arg2, s32 arg3); // PORT: host types, as in 4420.c
u8 *func_80004254(void *arg0, u8 *arg1, u8 *arg2, s32 arg3, s32 arg4, s32 arg5); // PORT: host types, as in 4420.c
u8 *func_80004458(void *arg0, u8 *arg1, u8 *arg2); // PORT: host types, as in 4420.c
u8 * Asset_LoadToSegment(s32 id, u8 *rom_start, u8 *rom_end, s32 arg3);
void func_800046C0(void *base_addr, intptr_t addr); // PORT: host types, as in 4420.c
void func_80004718(s32 arg0, u8 *arg1);
// PORT: func_800049B8 is declared in port_types.h
// PORT: func_80004B78 is declared in port_types.h
// PORT: BinArchive_GetCachedFile is declared in port_types.h


void func_80003F74(u8 *arg0, u8 *arg1, u8 *arg2, s32 arg3);
u8 * func_800042C0(u8 *arg0, u8 *arg1, s32 arg2, s32 arg3);
void func_800045E0(void *base_addr, intptr_t addr); // PORT: the pool block's arg (was u32)
// PORT: func_80004B4C is declared in port_types.h

#endif // _4420_H_
