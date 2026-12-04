#ifndef PORT_ACMD_H
#define PORT_ACMD_H
// PORT: addresses in the audio command list are host pointers, which do not fit the 32-bit command fields. Every
// command that carries one records the full pointer in a side table keyed by the command's slot (Port_AcmdAddr,
// src/port/audio_hle.cpp); the field keeps the low bits. PORT_ACMD_BE marks data in N64 byte order (sample data and
// ADPCM tables from the ROM); the rest (state, delay lines, CPU-written samples, the output) holds host-order 16-bit
// samples.
#include <stdint.h>

#define PORT_ACMD_NATIVE 0
#define PORT_ACMD_BE 1

unsigned int Port_AcmdAddr(void *cmd, uintptr_t addr, int kind);
#define PORT_ACMD_ADDR(pkt, s, kind) Port_AcmdAddr((void *)(pkt), (uintptr_t)(s), kind)

#endif
