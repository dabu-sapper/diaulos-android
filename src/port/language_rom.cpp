// The language ROM (language_rom.h): a European ROM whose text, worded pictures and announcer replace the US ones.
#include "language_rom.h"
#include "data_lift.h"
#include "file_io.h"
#include "rom_check.h"
#include "app_file.h"
#include "Engine.h"

#include <algorithm>
#include <cstdio>
#include <cstdlib>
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
    // The Game Boy character table used without a Game Boy cartridge (615D0.c D_80097680, set by func_800609D0
    // from func_8003514C's mode): the US ROM starts at the English one (D_80097380); the European ROMs start at
    // D_80097480 (modes 2, 3: French, German) or D_80097580 (modes 4, 5: Italian, Spanish). With the English table a
    // name with an accent (the Spanish ROM's trainer "ROLAN" with an acute A) is not found, and func_80060B28 loops
    // forever when the battle starts.
    uint32_t gbCharTable;
    // the announcer's comment candidate lists (290C0.c D_80091B90) in this ROM: ROM offset of its copy
    uint32_t commentLists;
};

constexpr LanguageRomInfo kLanguageRoms[] = {
    // Pokemon Stadium 2 (Spain), NP3S
    { "es", "ab1cdf753bed70487923ea3129278e45d6325773", 0x4385A0, 0x86C80, 0x87250, 0x87340, 0x87BE0, 0x14376F0,
      0x4AE3D0, 0x510760, 0x80097580, 0x92AB0 },
    // Pokemon Stadium 2 (France), NP3F
    { "fr", "d7e13535b671024a92822db01507e87bd42f68ec", 0x438290, 0x86A80, 0x87050, 0x87140, 0x879E0, 0x140F9F0,
      0x4AE0C0, 0x510450, 0x80097480, 0x928B0 },
    // Pokemon Stadium 2 (Germany), NP3D
    { "de", "6de05180d77e73dcf32d57af7c8c1529c7acda59", 0x438440, 0x86BC0, 0x87190, 0x87280, 0x87B20, 0x149F4B0,
      0x4AE270, 0x510600, 0x80097480, 0x929F0 },
    // Pokemon Stadium 2 (Italy), NP3I
    { "it", "4926db649c76521f61ae51c13e452a2c8001354c", 0x4385C0, 0x86CA0, 0x87270, 0x87360, 0x87C00, 0x1366F60,
      0x4AE3F0, 0x510780, 0x80097580, 0x92AD0 },
};

constexpr uint32_t kGbCharTablePointer = 0x80097680; // D_80097680
constexpr uint32_t kCommentLists = 0x80091B90;       // D_80091B90
constexpr uint32_t kCommentListsSize = 0x588;
constexpr uint32_t kCommentListsStart = 0x10; // the lists follow the root {calls, first node} and one node

// ROM table entries taken from the language ROM: the archives whose files differ between the US and European ROMs,
// with the same number of files (so the US code finds the same file at the same index): 1 textures (4CC20.c
// RM_TEXTURES: menu signs and other pictures with words on them), 2 the text archive (RM_TEXT), 3, 8 (RM_IMAGES),
// 11 (the Gym Leader Castle, team entry and battle prep archive), 12 and 13. Entry 9 differs too but is read by
// offsets kept in code (the Game Boy Tower, the menu widgets), so it stays the US one.
constexpr int kRomTableEntries[] = { 1, 2, 3, 8, 11, 12, 13 };

// The AI translation (translation/en.csv, one column): the US text archive rebuilt with its strings, seen at cartridge
// offset PORT_TEXT_ARCHIVE_BASE
constexpr uint32_t kUsTextArchive = 0x1D70000; // the US ROM table's entry 2
constexpr int kTextTables = 331;
std::vector<uint8_t> gTextArchive;
std::string gTextLang;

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

namespace {

void PutBe32(std::vector<uint8_t>& v, size_t at, uint32_t x) {
    v[at] = (uint8_t)(x >> 24);
    v[at + 1] = (uint8_t)(x >> 16);
    v[at + 2] = (uint8_t)(x >> 8);
    v[at + 3] = (uint8_t)x;
}

// A translation cell (UTF-8, translation/README.md's format) as the western ROMs' text bytes: Latin-1, the font's
// ♀ 0xBE and ♂ 0xA9, \xNN for a raw byte. The few letters past Latin-1 the columns use are spelled with ones the font
// has (Œ as OE, the ― dash as -).
std::string EncodeCell(const std::string& cell) {
    std::string out;
    for (size_t i = 0; i < cell.size();) {
        const unsigned char c = (unsigned char)cell[i];
        if (c == '\\' && i + 3 < cell.size() && cell[i + 1] == 'x' && isxdigit((unsigned char)cell[i + 2]) &&
            isxdigit((unsigned char)cell[i + 3])) {
            out += (char)strtol(cell.substr(i + 2, 2).c_str(), nullptr, 16);
            i += 4;
            continue;
        }
        uint32_t cp = c;
        int len = 1;
        if (c >= 0xF0) { cp = c & 0x07; len = 4; }
        else if (c >= 0xE0) { cp = c & 0x0F; len = 3; }
        else if (c >= 0xC0) { cp = c & 0x1F; len = 2; }
        for (int k = 1; k < len && i + k < cell.size(); k++) cp = (cp << 6) | ((unsigned char)cell[i + k] & 0x3F);
        i += len;
        if (cp == 0x2640) out += (char)0xBE;
        else if (cp == 0x2642) out += (char)0xA9;
        else if (cp == 0x0152) out += "OE";
        else if (cp == 0x0153) out += "oe";
        else if (cp >= 0x2010 && cp <= 0x2015) out += '-';
        else if (cp < 0x100) out += (char)cp;
        else out += '?';
    }
    return out;
}

} // namespace

std::string Port::LoadTextTranslation(const char* lang) {
    gTextArchive.clear();
    gTextLang.clear();
    std::string text, where;
    if (!Port::ReadAppFile("translation/en.csv", text, &where)) {
        return where + " not found";
    }
    const auto rows = Port::ParseCsv(text);
    if (rows.empty()) {
        return "translation/en.csv is empty";
    }
    size_t col = 0;
    for (size_t c = 0; c < rows[0].size(); c++) {
        if (rows[0][c] == lang) col = c;
    }
    if (col == 0) {
        return std::string("translation/en.csv has no ") + lang + " column";
    }
    // T<table, 3 hex>_<index, 3 decimal> -> the cell
    std::vector<std::vector<std::string>> cells(kTextTables);
    for (size_t r = 1; r < rows.size(); r++) {
        const auto& row = rows[r];
        unsigned table = 0, index = 0;
        if (row.size() <= col || row[col].empty() || sscanf(row[0].c_str(), "T%3x_%3u", &table, &index) != 2 ||
            table >= (unsigned)kTextTables) {
            continue;
        }
        if (cells[table].size() <= index) cells[table].resize(index + 1);
        cells[table][index] = row[col];
    }
    // the US archive: a 16-byte header (file count at +12), 16-byte file entries (offset from the archive, size), and
    // each file a string table (u32 count, count u32 offsets, NUL-terminated strings)
    const uint8_t* rom = Port::RomData();
    if (Port::RomSize() < kUsTextArchive + 16 || Be32(rom + kUsTextArchive + 12) != (uint32_t)kTextTables) {
        return "the US text archive was not found";
    }
    const uint8_t* us = rom + kUsTextArchive;
    std::vector<uint8_t> out(us, us + 16 + 16 * kTextTables);
    int replaced = 0;
    for (int t = 0; t < kTextTables; t++) {
        const uint32_t off = Be32(us + 16 + 16 * t), size = Be32(us + 16 + 16 * t + 4);
        const uint8_t* file = us + off;
        out.resize((out.size() + 15) & ~(size_t)15);
        const size_t start = out.size();
        if (size < 4) {
            out.insert(out.end(), file, file + size);
        } else {
            const uint32_t count = Be32(file);
            out.resize(start + 4 + 4 * (size_t)count);
            PutBe32(out, start, count);
            for (uint32_t i = 0; i < count; i++) {
                PutBe32(out, start + 4 + 4 * i, (uint32_t)(out.size() - start));
                const char* original = (const char*)file + Be32(file + 4 + 4 * i);
                if (i < cells[t].size() && !cells[t][i].empty() && original[0] != '\0') {
                    const std::string bytes = EncodeCell(cells[t][i]);
                    out.insert(out.end(), bytes.begin(), bytes.end());
                    replaced++;
                } else {
                    out.insert(out.end(), original, original + strlen(original));
                }
                out.push_back(0);
            }
        }
        PutBe32(out, 16 + 16 * t, (uint32_t)start);
        PutBe32(out, 16 + 16 * t + 4, (uint32_t)(out.size() - start));
    }
    out.resize((out.size() + 15) & ~(size_t)15);
    PutBe32(out, 8, (uint32_t)out.size());
    gTextArchive = std::move(out);
    gTextLang = lang;
    fprintf(stderr, "[language] %s AI translation: %d strings, text archive 0x%zX bytes\n", lang, replaced,
            gTextArchive.size());
    return "";
}

const char* Port::IdentifyLanguageRom(const std::string& path) {
    const std::string sha1 = Sha1HexFile(path);
    for (const LanguageRomInfo& info : kLanguageRoms) {
        if (sha1 == info.sha1) {
            return info.code;
        }
    }
    return "";
}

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

// The comment candidate lists: {u16 count; u16 sound ids[count]}, each padded to 4 bytes, one after another.
struct CommentList {
    uint32_t at; // offset in the block
    int count;
    int capacity; // ids the list's room holds (its padding included)
};

std::vector<CommentList> ParseCommentLists(const uint8_t* block, uint32_t size) {
    std::vector<CommentList> lists;
    uint32_t at = kCommentListsStart;
    while (at + 2 <= size) {
        const int count = Be16(block + at);
        if (count == 0 || count > 32) {
            break;
        }
        const uint32_t room = (2 + 2 * count + 3) & ~3u;
        lists.push_back({ at, count, (int)(room / 2) - 1 });
        at += room;
    }
    return lists;
}

// The US code names the lists by their US addresses (290C0.c D_80091C14 and others), so each US list takes the ids
// of the language ROM's list for the same comment: the one sharing the most sound ids with it. The Spanish, French
// and Italian blocks have the US layout (a list or two is a line longer or shorter); the German one is ordered
// differently and drops one comment, whose US list is emptied (count 0: no line, as in the German game).
void RemapCommentLists() {
    uint8_t* us = (uint8_t*)Lift_Resolve(kCommentLists);
    if (us == nullptr || gLang->commentLists + kCommentListsSize > gLangRom.size()) {
        return;
    }
    const uint8_t* lang = gLangRom.data() + gLang->commentLists;
    const std::vector<CommentList> usLists = ParseCommentLists(us, kCommentListsSize);
    const std::vector<CommentList> langLists = ParseCommentLists(lang, kCommentListsSize);
    int emptied = 0, cut = 0;
    for (const CommentList& u : usLists) {
        int best = -1, bestShared = 0;
        for (size_t j = 0; j < langLists.size(); j++) {
            const CommentList& l = langLists[j];
            int shared = 0;
            for (int a = 0; a < u.count; a++) {
                for (int b = 0; b < l.count; b++) {
                    shared += Be16(us + u.at + 2 + 2 * a) == Be16(lang + l.at + 2 + 2 * b);
                }
            }
            // ties: the list nearest to the same place
            if (shared > bestShared ||
                (shared == bestShared && shared > 0 &&
                 std::abs((int)l.at - (int)u.at) < std::abs((int)langLists[best].at - (int)u.at))) {
                best = (int)j;
                bestShared = shared;
            }
        }
        uint8_t* slot = us + u.at;
        if (best < 0) {
            slot[0] = 0; // keeps its room; func_80028ADC plays nothing for an empty list
            slot[1] = 0;
            emptied++;
            continue;
        }
        const CommentList& l = langLists[best];
        const int count = std::min(l.count, u.capacity);
        cut += count < l.count;
        memset(slot, 0, 2 + 2 * (size_t)u.capacity);
        slot[0] = (uint8_t)(count >> 8);
        slot[1] = (uint8_t)count;
        memcpy(slot + 2, lang + l.at + 2, 2 * (size_t)count);
    }
    if (emptied != 0 || cut != 0) {
        fprintf(stderr, "[language] announcer comments: %d US lists have no %s line, %d lists shortened\n", emptied,
                gLang->code, cut);
    }
}

extern "C" void Port_LangRomPatchResident(void) {
    if (gLang == nullptr && !gTextLang.empty()) {
        // the AI translation's names go through the European Game Boy character table of the nearest ROM (accents)
        void** table = (void**)Lift_Resolve(kGbCharTablePointer);
        void* target = Lift_Resolve(gTextLang == "fr" || gTextLang == "de" ? 0x80097480 : 0x80097580);
        if (table != nullptr && target != nullptr) {
            *table = target;
        }
    }
    if (gLang == nullptr) {
        return;
    }
    void** table = (void**)Lift_Resolve(kGbCharTablePointer);
    void* target = Lift_Resolve(gLang->gbCharTable);
    if (table != nullptr && target != nullptr) {
        *table = target;
    }
    // the audio tables must have as many entries as the US ones (checked again when the sound driver starts)
    for (const auto& t : { std::pair<uint32_t, uint32_t>{ 0x80086420, gLang->seqTable },
                           { 0x80085D60, gLang->fontTable }, { 0x80086330, gLang->sampleTable } }) {
        const uint8_t* usTable = (const uint8_t*)Lift_Resolve(t.first);
        if (usTable == nullptr || Be16(usTable) != Be16(gLangRom.data() + t.second)) {
            fprintf(stderr, "[language] the %s ROM's audio tables differ from the US ones: announcer stays English\n",
                    gLang->code);
            gLangAudio = false;
        }
    }
    if (gLangAudio) {
        RemapCommentLists();
    }
}

extern "C" int Port_LangRomActive(void) {
    return gLang != nullptr;
}

extern "C" const char* Port_LangRomCode(void) {
    return gLang != nullptr ? gLang->code : "";
}

extern "C" int Port_LangRomRead(uint32_t off, void* dst, size_t n) {
    if (!gTextArchive.empty() && off >= PORT_TEXT_ARCHIVE_BASE && off - PORT_TEXT_ARCHIVE_BASE < gTextArchive.size()) {
        const size_t at = off - PORT_TEXT_ARCHIVE_BASE;
        memcpy(dst, gTextArchive.data() + at, std::min(n, gTextArchive.size() - at));
        return 1;
    }
    if (gLang == nullptr || off < PORT_LANGUAGE_ROM_BASE || off >= PORT_TEXT_ARCHIVE_BASE) {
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
    if (!gTextArchive.empty() && count > 2) {
        table[2] = (int32_t)PORT_TEXT_ARCHIVE_BASE; // the text archive
    }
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
