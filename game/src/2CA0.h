#ifndef _2CA0_H_
#define _2CA0_H_

#include "global.h"


typedef struct SegmentEntry2CA0 {
    void *base;
    u32 size;
} SegmentEntry2CA0;

typedef struct MemmapFragment {
    u32 inst[2];
    char magic[8];
    u32 headerSize;
    u32 relocOffset;
    u32 sizeInRom;
    u32 sizeInRam;
    char data[1];
} MemmapFragment;

typedef struct MemmapRelocTable {
    u32 nRelocations;
    u32 relocations[1];
} MemmapRelocTable;


/* Function prototypes */
// PORT: Memmap_GetSegmentVaddr is declared in memmap.h
// PORT: Memmap_GetSegmentVaddrMask is declared in memmap.h
// PORT: Memmap_SetSegments is declared in memmap.h
// PORT: Memmap_RelocateFragment is declared in memmap.h
// PORT: Memmap_GetFragmentVaddrMask is declared in memmap.h
// PORT: Memmap_GetLoadedFragmentVaddr is declared in memmap.h


// PORT: Memmap_GetFragmentVaddr is declared in memmap.h

#endif // _2CA0_H_
