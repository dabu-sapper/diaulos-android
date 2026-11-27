/* PORT: not part of the decomp. Statically linked fragments (after Plethron's game/src/port_fragments.c).
 *
 * The table maps a fragment's ROM offset to the function its header jumps to (src/port/generated/
 * port_fragment_entries.c, tools/gen_fragment_entries.py). Loading still brings the fragment's image into memory: data
 * blobs are read from it, and code fragments keep the N64's block in the pool. */
#include <stdio.h>
#include <stdlib.h>
#include "global.h"
#include "../../src/port/DiaulosPort.h"
#include "../../src/port/data_lift.h"

struct PortFragmentEntry {
    unsigned romStart;
    unsigned textStart;
    void* entry;
    const char* name;
};
extern const struct PortFragmentEntry gPortFragmentEntries[];
static unsigned sPortSlotRom[240];

static const struct PortFragmentEntry* Port_FindFragment(uintptr_t romStart) {
    const struct PortFragmentEntry* e;

    for (e = gPortFragmentEntries; e->name != NULL; e++) {
        if (e->romStart == romStart) {
            return e;
        }
    }
    return NULL;
}

// PORT: the loaded image of each fragment by ROM start: Fragment_Load returns the static C entry, so the callers that
// free the image they got back (Fragment_LoadAndCall) free it through here
static void* sPortFragmentBlock[0x100];
static uintptr_t sPortFragmentRom[0x100];

void Port_FragmentRemember(uintptr_t romStart, void* block) {
    int i;
    for (i = 0; i < 0x100; i++) {
        if (sPortFragmentBlock[i] == NULL || sPortFragmentRom[i] == romStart) {
            sPortFragmentBlock[i] = block;
            sPortFragmentRom[i] = romStart;
            return;
        }
    }
}

void Port_FragmentFree(uintptr_t romStart) {
    int i;
    for (i = 0; i < 0x100; i++) {
        if (sPortFragmentBlock[i] != NULL && sPortFragmentRom[i] == romStart) {
            main_pool_try_free(sPortFragmentBlock[i]);
            sPortFragmentBlock[i] = NULL;
            return;
        }
    }
}

void* Port_FragmentEntry(uintptr_t romStart) {
    const struct PortFragmentEntry* e = Port_FindFragment(romStart);

    if (e == NULL) {
        fprintf(stderr, "[fragment] no statically linked fragment at ROM 0x%X\n", (unsigned)romStart);
    }
    return e ? e->entry : NULL;
}

unsigned Port_SlotRom(u32 slot) {
    return slot < 240 ? sPortSlotRom[slot] : 0;
}

// The slot a fragment image is linked in, from its entry `j target`. Callers compute the slot from a fragment symbol's
// address ((&D_81000000 & 0x0FF00000) >> 20) - 0x10, which works with the absolute symbols but not with host storage.
s32 Port_FragmentSlotOf(void* image, s32 fallback) {
    u32 insn = Port_ReadBE32(image);
    u32 link = (((insn & 0x03FFFFFF) << 2) | 0x80000000) & 0xFFF00000;

    if ((insn >> 26) == 2 && link >= 0x81000000 && link < 0x90000000) {
        return ((link & 0x0FF00000) >> 0x14) - 0x10;
    }
    return fallback;
}

// Called once a fragment image is in memory: its data starts fresh, as the N64 reloads it from ROM on every load (the
// asm-side data through the data lifter, src/port/data_lift.c).
void Port_FragmentLoaded(u32 slot, uintptr_t romStart) {
    static int sTrace = -1;
    const struct PortFragmentEntry* e = Port_FindFragment(romStart);
    u32 i;

    if (sTrace < 0) {
        sTrace = getenv("PORT_TRACE_FRAGMENTS") != NULL;
    }
    if (sTrace) {
        fprintf(stderr, "[fragment] slot %u: %s (ROM 0x%X) @frame %llu\n", (unsigned)slot, e && e->name ? e->name : "?",
                (unsigned)romStart, (unsigned long long)Port_ViTick());
    }
    if (slot < 240) {
        sPortSlotRom[slot] = (unsigned)romStart;
    }
    for (i = 0; i < gLiftImageCount; i++) {
        if (gLiftImages[i].rom == romStart && e != NULL) {
            Lift_LoadImage((int)i);
            break;
        }
    }
    // TODO(port): reset the fragment's C statics too (tools/gen_frag_sections.py, as Plethron does)
}

// A slot holding a data-only fragment (one with no statically linked code): its link addresses are read from the loaded
// image, not from the lifted copy of its data.
int Port_SlotIsDataBlob(u32 slot) {
    unsigned rom = Port_SlotRom(slot);

    return rom != 0 && Port_FindFragment(rom) == NULL;
}
