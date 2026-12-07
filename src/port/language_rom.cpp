// The language ROM (language_rom.h): a European ROM whose text, worded pictures and announcer replace the US ones.
#include "language_rom.h"
#include "data_lift.h"
#include "file_io.h"
#include "rom_check.h"

#include <algorithm>
#include <cstdio>
#include <cstring>
#include <vector>

namespace {

// Where a European ROM keeps what the port takes from it (tools/lang_rom/find_addrs.py prints these from the ROM).
// Table addresses are ROM offsets of the resident image's copies; bases are the cartridge addresses the audio tables'
// entries count from.
struct LanguageRomInfo {
    const char* code;
    const char* sha1;
    uint32_t romTable;     // 19 words (the US ROM's D_437620)
    uint32_t fontTable;    // sound font table (US 0x80085D60)
    uint32_t sampleTable;  // sample bank table (US 0x80086330)
    uint32_t seqTable;     // sequence table (US 0x80086420)
    uint32_t seqFontTable; // sequence -> sound fonts (US 0x80086CC0)
    uint32_t seqBase;      // US D_14D6660
    uint32_t fontBase;     // US D_4AD450
    uint32_t sampleBase;   // US D_50F7E0
};

// Resident data the language ROM sets otherwise (US addresses; found by comparing the two resident images with
// pointers taken back to their US targets):
// - pointers that start out at another of the US tables
struct PointerPatch {
    const char* code;
    uint32_t symbol; // US address of a lifted pointer
    uint32_t target; // US address it starts out at
};
// - bytes copied from the language ROM (counts and ids that differ)
struct BytePatch {
    const char* code;
    uint32_t symbol; // US address in lifted big-endian bytes
    uint32_t langRom; // language ROM offset of the same bytes
    uint32_t size;
};

constexpr PointerPatch kPointerPatches[] = {
    // the Game Boy character table used without a Game Boy cartridge (615D0.c func_800609D0): the European one
    // (US D_80097580, func_8003514C modes 4 and 5) instead of the English one. Names typed with accents (a Spanish
    // trainer name's "A" with an acute accent) are not in the English table, and func_80060B28 then loops forever.
    { "es", 0x80097680, 0x80097580 },
};

constexpr BytePatch kBytePatches[] = {
    // the announcer's comment candidates (290C0.c D_80091B90): one list has a third line in Spanish
    { "es", 0x80091B90 + 0x26C, 0x92790 + 0x320 + 0x26C, 8 },
};

// Pokemon Stadium 2 (Spain), NP3S
constexpr LanguageRomInfo kLanguageRoms[] = {
    { "es", "ab1cdf753bed70487923ea3129278e45d6325773", 0x4385A0, 0x86C80, 0x87250, 0x87340, 0x87BE0, 0x14376F0,
      0x4AE3D0, 0x510760 },
};

// ROM table entries taken from the language ROM: the archives whose files differ between the US and European ROMs,
// with the same number of files (so the US code finds the same file at the same index): 1 textures (4CC20.c
// RM_TEXTURES: menu signs and other pictures with words on them), 2 the text archive (RM_TEXT), 3, 8 (RM_IMAGES),
// 11 (the Gym Leader Castle, team entry and battle prep archive), 12 and 13. Entry 9 differs too but is read by
// offsets kept in code (the Game Boy Tower, the menu widgets), so it stays the US one.
constexpr int kRomTableEntries[] = { 1, 2, 3, 8, 11, 12, 13 };

std::vector<uint8_t> gLangRom;
const LanguageRomInfo* gLang = nullptr;
uint32_t gBanksSeen = 0; // sample banks read from the language ROM so far (the log line)
bool gLangAudio = false; // the announcer too (the audio tables matched the US ones)

uint32_t Be32(const uint8_t* p) {
    return ((uint32_t)p[0] << 24) | ((uint32_t)p[1] << 16) | ((uint32_t)p[2] << 8) | p[3];
}
uint16_t Be16(const uint8_t* p) {
    return (uint16_t)((p[0] << 8) | p[1]);
}

// The byte size of a big-endian audio table (header and entries) at p
size_t AudioTableSize(const uint8_t* p) {
    return 16 + 16 * (size_t)(int16_t)Be16(p);
}

// The byte size of a big-endian sequence-to-fonts table for `count` sequences: a u16 offset per sequence, then the
// lists (a count byte and that many font ids) the offsets point at
size_t SeqFontTableSize(const uint8_t* p, size_t limit, int count) {
    size_t end = (size_t)count * 2;
    for (int i = 0; i < count; i++) {
        size_t at = Be16(p + i * 2);
        if (at >= limit) {
            return 0;
        }
        end = std::max(end, at + 1 + p[at]);
    }
    return end;
}

} // namespace

std::string Port::LoadLanguageRom(const char* path) {
    gLang = nullptr;
    gLangRom.clear();
    FILE* f = OpenFileUtf8(path, "rb");
    if (f == nullptr) {
        return "cannot be read";
    }
    std::vector<uint8_t> rom;
    fseek(f, 0, SEEK_END);
    long n = ftell(f);
    fseek(f, 0, SEEK_SET);
    if (n <= 0) {
        fclose(f);
        return "is empty";
    }
    rom.resize((size_t)n);
    size_t got = fread(rom.data(), 1, rom.size(), f);
    fclose(f);
    if (got != rom.size()) {
        return "cannot be read";
    }
    const std::string sha1 = Sha1Hex(rom.data(), rom.size());
    for (const LanguageRomInfo& info : kLanguageRoms) {
        if (sha1 == info.sha1) {
            gLangRom = std::move(rom);
            gLang = &info;
            gLangAudio = true;
            fprintf(stderr, "[language] %s ROM %s: text and announcer from it\n", info.code, path);
            return "";
        }
    }
    return "is not a ROM the port knows (SHA-1 " + sha1 + ")";
}

extern "C" void Port_LangRomPatchResident(void) {
    if (gLang == nullptr) {
        return;
    }
    for (const PointerPatch& p : kPointerPatches) {
        if (strcmp(p.code, gLang->code) == 0) {
            void** at = (void**)Lift_Resolve(p.symbol);
            void* target = Lift_Resolve(p.target);
            if (at != nullptr && target != nullptr) {
                *at = target;
            }
        }
    }
    for (const BytePatch& p : kBytePatches) {
        if (strcmp(p.code, gLang->code) == 0) {
            uint8_t* at = (uint8_t*)Lift_Resolve(p.symbol);
            if (at != nullptr && p.langRom + p.size <= gLangRom.size()) {
                memcpy(at, gLangRom.data() + p.langRom, p.size);
            }
        }
    }
}

extern "C" int Port_LangRomActive(void) {
    return gLang != nullptr;
}

extern "C" const char* Port_LangRomCode(void) {
    return gLang != nullptr ? gLang->code : "";
}

extern "C" int Port_LangRomRead(uint32_t off, void* dst, size_t n) {
    if (gLang == nullptr || off < PORT_LANGUAGE_ROM_BASE) {
        return 0;
    }
    size_t at = off - PORT_LANGUAGE_ROM_BASE;
    if (at >= gLangRom.size()) {
        return 0;
    }
    memcpy(dst, gLangRom.data() + at, std::min(n, gLangRom.size() - at));
    // the log names each sample bank the first time the sound driver reads from it (the announcer's are 5, 6 and 8)
    if (gLangAudio && at >= gLang->sampleBase) {
        const uint8_t* table = gLangRom.data() + gLang->sampleTable;
        const int banks = std::min<int>((int16_t)Be16(table), 32);
        for (int i = 0; i < banks; i++) {
            const uint32_t start = gLang->sampleBase + Be32(table + 16 + i * 16);
            const uint32_t size = Be32(table + 16 + i * 16 + 4);
            if (at >= start && at < start + size && !(gBanksSeen & (1u << i))) {
                gBanksSeen |= 1u << i;
                fprintf(stderr, "[language] sample bank %d read from the %s ROM\n", i, gLang->code);
            }
        }
    }
    return 1;
}

extern "C" void Port_LangRomPatchRomTable(int32_t* table, int count) {
    if (gLang == nullptr) {
        return;
    }
    for (int entry : kRomTableEntries) {
        if (entry < count) {
            table[entry] = (int32_t)(PORT_LANGUAGE_ROM_BASE + Be32(gLangRom.data() + gLang->romTable + entry * 4));
        }
    }
}

extern "C" void Port_LangRomPatchAudioTables(uint8_t* seqTable, uint8_t* fontTable, uint8_t* sampleTable,
                                             uint8_t* seqFontTable) {
    if (gLang == nullptr || !gLangAudio) {
        return;
    }
    const uint8_t* rom = gLangRom.data();
    struct {
        const char* name;
        uint8_t* us;
        uint32_t lang;
    } tables[] = { { "sequence", seqTable, gLang->seqTable },
                   { "sound font", fontTable, gLang->fontTable },
                   { "sample bank", sampleTable, gLang->sampleTable } };
    // The US code picks sequences, fonts and banks by number, so the language ROM's tables must have as many entries
    for (const auto& t : tables) {
        if (Be16(rom + t.lang) != Be16(t.us)) {
            fprintf(stderr, "[language] the %s ROM's %s table has %d entries, the US one %d: announcer stays English\n",
                    gLang->code, t.name, Be16(rom + t.lang), Be16(t.us));
            gLangAudio = false; // the text stays the language ROM's
            return;
        }
    }
    const int sequences = (int16_t)Be16(seqTable);
    const size_t usSeqFonts = SeqFontTableSize(seqFontTable, 0x10000, sequences);
    const size_t langSeqFonts = SeqFontTableSize(rom + gLang->seqFontTable, 0x10000, sequences);
    for (const auto& t : tables) {
        memcpy(t.us, rom + t.lang, AudioTableSize(t.us));
    }
    if (usSeqFonts != 0 && usSeqFonts == langSeqFonts) {
        memcpy(seqFontTable, rom + gLang->seqFontTable, usSeqFonts);
    } else {
        fprintf(stderr, "[language] sequence font tables differ in size (%zu, %zu): the US one stays\n", usSeqFonts,
                langSeqFonts);
    }
}

extern "C" uint32_t Port_LangRomAudioBase(int kind, uint32_t usBase) {
    if (gLang == nullptr || !gLangAudio) {
        return usBase;
    }
    switch (kind) {
        case 0:
            return PORT_LANGUAGE_ROM_BASE + gLang->seqBase;
        case 1:
            return PORT_LANGUAGE_ROM_BASE + gLang->fontBase;
        case 2:
            return PORT_LANGUAGE_ROM_BASE + gLang->sampleBase;
        default:
            return usBase;
    }
}
