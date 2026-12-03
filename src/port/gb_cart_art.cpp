// See gb_cart_art.h. From Stadion's gb_cart_art.cpp (Gen 1), with Gen 2 added for Diaulos. Gen 1's decompressor
// follows UncompressSpriteData (pret/pokered home/uncompress.asm): two bit planes, each run-length coded in
// 2-pixel-wide columns, then differential (and optionally XOR) decoded. Gen 2's is the LZ of pret/pokecrystal
// home/decompress.asm.
#include "gb_cart_art.h"

#include <algorithm>
#include <cstring>

namespace Port {

namespace {

size_t Find(const std::vector<uint8_t>& rom, const uint8_t* pat, size_t n, size_t from = 0, size_t to = SIZE_MAX) {
    to = std::min(to, rom.size());
    if (to < n) return SIZE_MAX;
    for (size_t i = from; i + n <= to; i++) {
        if (memcmp(&rom[i], pat, n) == 0) return i;
    }
    return SIZE_MAX;
}

struct BitReader {
    const std::vector<uint8_t>& d;
    size_t bit;
    bool bad = false;
    int Bit() {
        if ((bit >> 3) >= d.size()) {
            bad = true;
            return 0;
        }
        int b = (d[bit >> 3] >> (7 - (bit & 7))) & 1;
        bit++;
        return b;
    }
    int Int(int n) {
        int v = 0;
        while (n--) v = (v << 1) | Bit();
        return v;
    }
};

const uint8_t kNybble[2][16] = {
    { 0x0, 0x1, 0x3, 0x2, 0x7, 0x6, 0x4, 0x5, 0xf, 0xe, 0xc, 0xd, 0x8, 0x9, 0xb, 0xa },
    { 0xf, 0xe, 0xc, 0xd, 0x8, 0x9, 0xb, 0xa, 0x0, 0x1, 0x3, 0x2, 0x7, 0x6, 0x4, 0x5 },
};

// planes[k][c * rows + r]: byte of plane k, tile column c, pixel row r (the game's column-major sprite buffers)
bool Uncompress(const std::vector<uint8_t>& rom, size_t at, int& tilesW, int& tilesH, std::vector<uint8_t> planes[2]) {
    BitReader in{ rom, at * 8 };
    tilesW = in.Int(4);
    tilesH = in.Int(4);
    if (tilesW == 0 || tilesH == 0 || tilesW > 7 || tilesH > 7) return false;
    const int rows = tilesH * 8, cols = tilesW, size = rows * cols;

    auto fill = [&](std::vector<uint8_t>& out) -> bool {
        std::vector<uint8_t> groups; // 2-bit groups in stream order: (cols * 4) strips, each `rows` tall
        const size_t n = (size_t)size * 4;
        groups.reserve(n);
        bool rle = in.Bit() == 0;
        while (groups.size() < n && !in.bad) {
            if (rle) {
                int i = 0;
                while (in.Bit() && !in.bad) {
                    if (++i > 15) return false;
                }
                size_t count = ((size_t)2 << i) - 1 + (size_t)in.Int(i + 1);
                if (groups.size() + count > n) return false;
                groups.insert(groups.end(), count, 0);
            } else {
                for (;;) {
                    int g = in.Int(2);
                    if (g == 0 || in.bad) break;
                    groups.push_back((uint8_t)g);
                    if (groups.size() >= n) break;
                }
            }
            rle = !rle;
        }
        if (in.bad || groups.size() != n) return false;
        out.assign(size, 0);
        for (int c = 0; c < cols; c++) {
            for (int r = 0; r < rows; r++) {
                uint8_t v = 0;
                for (int j = 0; j < 4; j++) v = (uint8_t)((v << 2) | groups[(size_t)(c * 4 + j) * rows + r]);
                out[c * rows + r] = v;
            }
        }
        return true;
    };
    auto delta = [&](std::vector<uint8_t>& p) {
        for (int r = 0; r < rows; r++) {
            int last = 0;
            for (int c = 0; c < cols; c++) {
                uint8_t& b = p[c * rows + r];
                uint8_t hi = kNybble[last][b >> 4];
                last = hi & 1;
                uint8_t lo = kNybble[last][b & 15];
                last = lo & 1;
                b = (uint8_t)((hi << 4) | lo);
            }
        }
    };

    const int first = in.Bit(); // which buffer the first plane goes to
    if (!fill(planes[first])) return false;
    int mode = in.Bit();
    if (mode) mode += in.Bit();
    if (!fill(planes[first ^ 1])) return false;
    std::vector<uint8_t>& p1 = planes[first];
    std::vector<uint8_t>& p2 = planes[first ^ 1];
    if (mode == 0) {
        delta(planes[0]);
        delta(planes[1]);
    } else {
        if (mode == 2) delta(p2);
        delta(p1);
        for (int i = 0; i < size; i++) p2[i] ^= p1[i];
    }
    return true;
}

// UncompressMonSprite's bank choice: "cp index / ld a, bank / jr z|c" groups, separated by "ld a, b", then a default
struct BankRule {
    struct Step { uint8_t op, index, bank; };
    std::vector<Step> steps;
    uint8_t fallback = 0;
    int Bank(uint8_t index) const {
        for (const Step& s : steps) {
            if ((s.op == 0x28 && index == s.index) || (s.op == 0x38 && index < s.index)) return s.bank;
        }
        return fallback;
    }
};

// every such chain in the home bank (other code can look alike: the caller keeps the one whose pic decodes)
std::vector<BankRule> FindBankRules(const std::vector<uint8_t>& rom) {
    std::vector<BankRule> rules;
    auto group = [&](size_t p) {
        return p + 6 < rom.size() && rom[p] == 0xFE && rom[p + 2] == 0x3E && (rom[p + 4] == 0x28 || rom[p + 4] == 0x38);
    };
    const size_t end = std::min<size_t>(rom.size(), 0x4000); // home bank
    for (size_t p = 0; p < end; p++) {
        BankRule r;
        size_t q = p;
        while (group(q)) {
            r.steps.push_back({ rom[q + 4], rom[q + 1], rom[q + 3] });
            q += 6;
            if (q < rom.size() && rom[q] == 0x78) { // ld a, b: another group follows
                q++;
                continue;
            }
            break;
        }
        // the last group jumps over "ld a, <default bank>"
        if (r.steps.size() >= 4 && rom[q - 2] == 0x38 && rom[q - 1] == 0x02 && q + 1 < rom.size() && rom[q] == 0x3E) {
            r.fallback = rom[q + 1];
            rules.push_back(r);
            p = q;
        }
    }
    return rules;
}

uint32_t Rgb555(uint16_t c) {
    auto x = [](int v) { return (uint32_t)((v << 3) | (v >> 2)); };
    return (x(c & 31) << 16) | (x((c >> 5) & 31) << 8) | x((c >> 10) & 31);
}


// ---- Gen 2 (Gold, Silver, Crystal) ----

// Gen 2's LZ (home/decompress.asm): commands in the top 3 bits, length - 1 in the low 5 (or, after 111, the command in
// bits 2-4 and a 10-bit length); 4-6 copy from the output: a byte with bit 7 set is a negative offset from the
// current position (minus 1), else a 15-bit offset from the start (two bytes, big-endian). $FF ends the stream.
bool Gen2Decompress(const std::vector<uint8_t>& rom, size_t at, std::vector<uint8_t>& out, size_t maxOut = 0x2000) {
    out.clear();
    auto byte = [&](uint8_t& v) {
        if (at >= rom.size()) return false;
        v = rom[at++];
        return true;
    };
    for (;;) {
        uint8_t c;
        if (!byte(c)) return false;
        if (c == 0xFF) return true;
        int cmd = c >> 5;
        size_t len;
        if (cmd == 7) {
            uint8_t lo;
            if (!byte(lo)) return false;
            cmd = (c >> 2) & 7;
            len = ((size_t)(c & 3) << 8 | lo) + 1;
            if (cmd == 7) return false; // (the game would take it for $FF or a repeat: never in a real pic)
        } else {
            len = (size_t)(c & 0x1F) + 1;
        }
        if (out.size() + len > maxOut) return false;
        switch (cmd) {
            case 0: // literal
                for (size_t i = 0; i < len; i++) {
                    uint8_t v;
                    if (!byte(v)) return false;
                    out.push_back(v);
                }
                break;
            case 1: { // iterate
                uint8_t v;
                if (!byte(v)) return false;
                out.insert(out.end(), len, v);
                break;
            }
            case 2: { // alternate
                uint8_t v[2];
                if (!byte(v[0]) || !byte(v[1])) return false;
                for (size_t i = 0; i < len; i++) out.push_back(v[i & 1]);
                break;
            }
            case 3: // zero
                out.insert(out.end(), len, 0);
                break;
            default: { // 4 repeat, 5 flip (bit-reversed), 6 reverse (read backwards)
                uint8_t o;
                if (!byte(o)) return false;
                long from;
                if (o & 0x80) {
                    from = (long)out.size() - (o & 0x7F) - 1;
                } else {
                    uint8_t lo;
                    if (!byte(lo)) return false;
                    from = (long)((o << 8) | lo);
                }
                for (size_t i = 0; i < len; i++) {
                    const long src = cmd == 6 ? from - (long)i : from + (long)i;
                    if (src < 0 || src >= (long)out.size()) return false;
                    uint8_t v = out[(size_t)src];
                    if (cmd == 5) {
                        uint8_t r = 0;
                        for (int b = 0; b < 8; b++) r |= (uint8_t)(((v >> b) & 1) << (7 - b));
                        v = r;
                    }
                    out.push_back(v);
                }
                break;
            }
        }
    }
}

constexpr int kGen2Species = 251;
constexpr int kGen2Unown = 201; // its pics have their own table: the entry is $FF filler

bool Gen2PicPointer(const std::vector<uint8_t>& rom, size_t at) {
    const uint16_t addr = (uint16_t)(rom[at + 1] | (rom[at + 2] << 8));
    return addr >= 0x4000 && addr < 0x8000 && rom[at] < 0x80;
}

// every place that holds 251 (front, back) pointer pairs; the caller keeps the one whose pics decode
std::vector<size_t> FindGen2PicTables(const std::vector<uint8_t>& rom) {
    std::vector<size_t> found;
    const size_t span = (size_t)kGen2Species * 6;
    for (size_t p = 0x4000; p + span <= rom.size(); p++) {
        bool ok = true;
        for (int i = 0; i < kGen2Species && ok; i++) {
            if (i + 1 == kGen2Unown) continue;
            ok = Gen2PicPointer(rom, p + (size_t)i * 6) && Gen2PicPointer(rom, p + (size_t)i * 6 + 3);
        }
        if (ok) found.push_back(p);
        if (found.size() >= 8) break;
    }
    return found;
}

// FixPicBank, per game: the bank byte as stored -> the bank the pic is in
struct BankFix {
    int add = 0;                           // Crystal: + PICS_FIX
    std::vector<std::pair<uint8_t, uint8_t>> remap; // Gold/Silver: .FixPicBankTable
    uint8_t Bank(uint8_t stored) const {
        for (auto [from, to] : remap) {
            if (from == stored) return to;
        }
        return (uint8_t)(stored + add);
    }
};

std::vector<BankFix> Gen2BankFixes(const std::vector<uint8_t>& rom) {
    std::vector<BankFix> fixes;
    // Gold/Silver's .FixPicBankTable: db $13, x / db $14, y / db $1f, z / db -1
    for (size_t p = 0; p + 7 <= rom.size(); p++) {
        if (rom[p] == 0x13 && rom[p + 2] == 0x14 && rom[p + 4] == 0x1F && rom[p + 6] == 0xFF && rom[p + 1] < 0x80 &&
            rom[p + 3] < 0x80 && rom[p + 5] < 0x80) {
            BankFix f;
            f.remap = { { 0x13, rom[p + 1] }, { 0x14, rom[p + 3] }, { 0x1F, rom[p + 5] } };
            fixes.push_back(f);
            if (fixes.size() >= 4) break;
        }
    }
    fixes.push_back(BankFix{ 0x36, {} }); // Crystal (PICS_FIX)
    fixes.push_back(BankFix{});           // the stored bank as it is
    return fixes;
}

// the first frame of a front pic: tiles x tiles (column-major), as 2-bit shades
bool Gen2FrontPic(const std::vector<uint8_t>& rom, size_t table, const BankFix& fix, int dex, int tiles,
                  std::vector<uint8_t>& out, std::vector<uint8_t>* whole = nullptr) {
    const size_t e = table + (size_t)(dex - 1) * 6;
    const uint16_t addr = (uint16_t)(rom[e + 1] | (rom[e + 2] << 8));
    const size_t at = (size_t)fix.Bank(rom[e]) * 0x4000 + (addr - 0x4000);
    std::vector<uint8_t> raw;
    const size_t need = (size_t)tiles * tiles * 16;
    if (!Gen2Decompress(rom, at, raw) || raw.size() < need || raw.size() % 16 != 0) return false;
    out.assign(raw.begin(), raw.begin() + need);
    if (whole != nullptr) *whole = std::move(raw);
    return true;
}


// ---- Crystal's front pic animations (pret/pokecrystal engine/gfx/pic_animation.asm) ----

// a byte pattern with wildcards (-1)
size_t FindPattern(const std::vector<uint8_t>& rom, std::initializer_list<int> pat, size_t from = 0) {
    const std::vector<int> p(pat);
    for (size_t i = from; i + p.size() <= rom.size(); i++) {
        size_t k = 0;
        while (k < p.size() && (p[k] < 0 || rom[i + k] == p[k])) k++;
        if (k == p.size()) return i;
    }
    return SIZE_MAX;
}

size_t Far(uint8_t bank, uint16_t addr) {
    return (size_t)bank * 0x4000 + (addr - 0x4000);
}

uint16_t Word(const std::vector<uint8_t>& rom, size_t at) {
    return at + 1 < rom.size() ? (uint16_t)(rom[at] | (rom[at + 1] << 8)) : 0;
}

// Expands dex's animation script (anim.asm) into art.frames and art.timeline; `raw`: the whole decompressed pic
// (the first frame's tiles, then the tiles the frames use), tiles x tiles, column-major.
void DecodeCrystalAnimation(const std::vector<uint8_t>& rom, const std::vector<uint8_t>& raw, int tiles, int dex,
                            GbCartArt& art) {
    // GetMonAnimPointer: ld c, BANK(UnownAnimationPointers) / ld hl, .. / ld de, .. / call PokeAnim_IsUnown /
    // jr z / ld c, BANK(AnimationPointers) / ld hl, AnimationPointers / ld de, AnimationIdlePointers
    const size_t a = FindPattern(rom, { 0x0E, -1, 0x21, -1, -1, 0x11, -1, -1, 0xCD, -1, -1, 0x28, -1, 0x0E, -1, 0x21,
                                        -1, -1, 0x11, -1, -1 });
    // GetMonFramesPointer: cp JOHTO_POKEMON / ld b, BANK(FramesPointers) / ld c, BANK(KantoFrames) /
    // ld hl, FramesPointers / jr c / ld c, BANK(JohtoFrames)
    const size_t f = FindPattern(rom, { 0xFE, 0x98, 0x06, -1, 0x0E, -1, 0x21, -1, -1, 0x38, -1, 0x0E, -1 });
    // GetMonBitmaskPointer: ld a, BANK(UnownBitmasksPointers) / ld hl, .. / jr z / ld a, BANK(BitmasksPointers) /
    // ld hl, BitmasksPointers / ld [wPokeAnimBitmaskBank], a
    const size_t b = FindPattern(rom, { 0x3E, -1, 0x21, -1, -1, 0x28, -1, 0x3E, -1, 0x21, -1, -1, 0xEA });
    if (a == SIZE_MAX || f == SIZE_MAX || b == SIZE_MAX) return;
    const uint8_t animBank = rom[a + 14];
    const size_t script = Far(animBank, Word(rom, Far(animBank, Word(rom, a + 16)) + (size_t)(dex - 1) * 2));
    const uint8_t framesBank = dex >= 152 ? rom[f + 12] : rom[f + 5];
    const size_t framesTable = Far(framesBank, Word(rom, Far(rom[f + 3], Word(rom, f + 7)) + (size_t)(dex - 1) * 2));
    const uint8_t maskBank = rom[b + 8];
    const size_t masks = Far(maskBank, Word(rom, Far(maskBank, Word(rom, b + 10)) + (size_t)(dex - 1) * 2));
    const int cells = tiles * tiles, maskBytes = (cells + 7) / 8, rawTiles = (int)(raw.size() / 16);

    // the picture of frame command `cmd` (0: the still picture), or -1 when the data does not hold together
    std::vector<int> frameOf(256, -2);
    auto picture = [&](int cmd) -> int {
        if (frameOf[cmd] != -2) return frameOf[cmd];
        frameOf[cmd] = -1;
        std::vector<int> map(cells);
        for (int i = 0; i < cells; i++) map[i] = i; // cell i (column-major) shows tile i
        if (cmd > 0) {
            size_t at = Far(framesBank, Word(rom, framesTable + (size_t)(cmd - 1) * 2));
            if (at >= rom.size()) return -1;
            const size_t mask = masks + (size_t)rom[at++] * maskBytes;
            if (mask + maskBytes > rom.size()) return -1;
            // the bits go down each column, then to the next column (PokeAnim_ConvertAndApplyBitmask .NextBit)
            for (int bit = 0; bit < cells; bit++) {
                if (!((rom[mask + bit / 8] >> (bit & 7)) & 1)) continue;
                if (at >= rom.size() || rom[at] >= rawTiles) return -1;
                map[bit] = rom[at++];
            }
        }
        std::vector<uint8_t> img((size_t)cells * 64);
        const int w = tiles * 8;
        for (int i = 0; i < cells; i++) {
            const int tx = i / tiles, ty = i % tiles;
            const uint8_t* t = &raw[(size_t)map[i] * 16];
            for (int r = 0; r < 8; r++) {
                for (int x = 0; x < 8; x++) {
                    const int bit = 7 - x;
                    img[(size_t)(ty * 8 + r) * w + tx * 8 + x] =
                        (uint8_t)(((t[r * 2] >> bit) & 1) | (((t[r * 2 + 1] >> bit) & 1) << 1));
                }
            }
        }
        art.frames.push_back(std::move(img));
        return frameOf[cmd] = (int)art.frames.size() - 1;
    };
    art.frames.clear();
    if (picture(0) != 0) return;

    // the script: (frame, duration) pairs; $FE n: setrepeat, $FD i: dorepeat (back to command i), $FF: end
    std::vector<std::pair<int, int>> timeline;
    int index = 0, repeat = 0, ticks = 0;
    for (int steps = 0; steps < 512; steps++) {
        const size_t at = script + (size_t)index * 2;
        if (at + 1 >= rom.size()) return;
        const uint8_t cmd = rom[at], param = rom[at + 1];
        index++;
        if (cmd == 0xFF) {
            if (timeline.empty()) return;
            art.timeline = std::move(timeline);
            art.timelineTicks = ticks;
            return;
        }
        if (cmd == 0xFE) {
            repeat = param;
            continue;
        }
        if (cmd == 0xFD) {
            if (repeat == 0 || --repeat == 0) continue;
            index = param;
            continue;
        }
        const int pic = picture(cmd);
        if (pic < 0 || param == 0) {
            art.frames.resize(1);
            return;
        }
        timeline.push_back({ pic, param });
        ticks += param;
    }
    art.frames.resize(1);
}

bool DecodeGen2(const std::vector<uint8_t>& rom, GbCartArt& art) {
    // Bulbasaur's base stats: No. 1, 45/49/49/45/65/65, Grass/Poison, catch rate 45, base exp 64
    static const uint8_t kBulbasaur[] = { 0x01, 0x2D, 0x31, 0x31, 0x2D, 0x41, 0x41, 0x16, 0x03, 0x2D, 0x40 };
    const size_t stats = Find(rom, kBulbasaur, sizeof kBulbasaur);
    if (stats == SIZE_MAX || stats + (size_t)kGen2Species * 32 > rom.size()) return false;
    auto picTiles = [&](int dex) -> int {
        const uint8_t* entry = &rom[stats + (size_t)(dex - 1) * 32];
        if (entry[0] != dex) return 0;
        const int size = entry[0x11];
        return (size >> 4) == (size & 15) && (size & 15) >= 5 && (size & 15) <= 7 ? (size & 15) : 0;
    };
    const int tiles = picTiles(art.dex);
    if (tiles == 0) return false;
    // the table and the bank fix: Bulbasaur, the three starters' last forms and the label Pokémon must all decode
    std::vector<uint8_t> pic, raw;
    bool found = false;
    const std::vector<BankFix> fixes = Gen2BankFixes(rom);
    for (size_t table : FindGen2PicTables(rom)) {
        for (const BankFix& fix : fixes) {
            bool ok = true;
            for (int dex : { 1, 3, 6, 9, 157, 160, art.dex }) {
                std::vector<uint8_t> check;
                const int t = picTiles(dex);
                if (t == 0 || !Gen2FrontPic(rom, table, fix, dex, t, check, dex == art.dex ? &raw : nullptr)) {
                    ok = false;
                    break;
                }
                if (dex == art.dex) pic = std::move(check);
            }
            if (ok) {
                found = true;
                break;
            }
        }
        if (found) break;
    }
    if (!found) return false;
    art.width = art.height = tiles * 8;
    art.shade.resize((size_t)art.width * art.height);
    for (int t = 0; t < tiles * tiles; t++) {
        const int tx = t / tiles, ty = t % tiles; // column-major
        for (int r = 0; r < 8; r++) {
            const uint8_t lo = pic[(size_t)t * 16 + r * 2], hi = pic[(size_t)t * 16 + r * 2 + 1];
            for (int b = 0; b < 8; b++) {
                const int bit = 7 - b;
                art.shade[(size_t)(ty * 8 + r) * art.width + tx * 8 + b] =
                    (uint8_t)(((lo >> bit) & 1) | (((hi >> bit) & 1) << 1));
            }
        }
    }
    if (art.version == "crystal") {
        DecodeCrystalAnimation(rom, raw, tiles, art.dex, art);
    }
    // PokemonPalettes: entry 000 (RGB 30,22,17 / 16,14,19, normal and shiny), then 8 bytes per Pokémon: the normal
    // pair, then the shiny pair
    static const uint8_t kPal000[] = { 0xDE, 0x46, 0xD0, 0x4D, 0xDE, 0x46, 0xD0, 0x4D };
    const size_t pals = Find(rom, kPal000, sizeof kPal000);
    if (pals != SIZE_MAX && pals + (size_t)(art.dex + 1) * 8 <= rom.size()) {
        const size_t pal = pals + (size_t)art.dex * 8 + (art.shiny ? 4 : 0);
        art.rgb[0] = Rgb555(0x7FFF);
        art.rgb[1] = Rgb555((uint16_t)(rom[pal] | (rom[pal + 1] << 8)));
        art.rgb[2] = Rgb555((uint16_t)(rom[pal + 2] | (rom[pal + 3] << 8)));
        art.rgb[3] = Rgb555(0);
        art.romPalette = true;
    }
    return true;
}

} // namespace

std::string GbCartVersion(const std::vector<uint8_t>& rom) {
    if (rom.size() < 0x150) return "";
    std::string title(rom.begin() + 0x134, rom.begin() + 0x144);
    // Gen 2: "POKEMON_GLDAAUE", "POKEMON_SLVAAXJ", "PM_CRYSTAL\0BYTE" (title, then the product code)
    if (title.rfind("POKEMON_GLD", 0) == 0) return "gold";
    if (title.rfind("POKEMON_SLV", 0) == 0) return "silver";
    if (title.rfind("PM_CRYSTAL", 0) == 0) return "crystal";
    if (title.rfind("POKEMON ", 0) != 0) return "";
    if (title.find("YEL") != std::string::npos) return "yellow"; // "POKEMON YELLOW", "POKEMON YELAPSD" ...
    if (title.find("GREEN") != std::string::npos) return "green";
    if (title.find("BLUE") != std::string::npos) return "blue";
    if (title.find("RED") != std::string::npos) return "red";
    return "";
}

int GbCartLabelDex(const std::string& v) {
    return v == "yellow" ? 25 : v == "red" ? 6 : v == "green" ? 3 : v == "blue" ? 9 : v == "gold" ? 250
           : v == "silver" ? 249 : v == "crystal" ? 245 : 0;
}

const std::vector<uint8_t>& GbCartArt::FrameAt(uint64_t tick) const {
    if (timeline.empty() || timelineTicks <= 0) return shade;
    uint64_t t = tick % (uint64_t)timelineTicks;
    for (const auto& [frame, ticks] : timeline) {
        if (t < (uint64_t)ticks) return frames[frame];
        t -= (uint64_t)ticks;
    }
    return shade;
}

bool DecodeGbCartArt(const std::vector<uint8_t>& rom, GbCartArt& art, bool shiny) {
    art = GbCartArt();
    art.version = GbCartVersion(rom);
    if (art.version.empty()) return false;
    art.dex = GbCartLabelDex(art.version);
    art.generation = art.version == "gold" || art.version == "silver" || art.version == "crystal" ? 2 : 1;
    if (art.generation == 2) {
        art.shiny = shiny;
        if (DecodeGen2(rom, art)) return true;
        art.width = art.height = 0;
        art.shade.clear();
        return false;
    }

    // Bulbasaur's base stats: No. 1, 45/49/49/45/65, Grass/Poison, catch rate 45, base exp 64, 5x5 sprite
    static const uint8_t kBulbasaur[] = { 0x01, 0x2D, 0x31, 0x31, 0x2D, 0x41, 0x16, 0x03, 0x2D, 0x40, 0x55 };
    const size_t stats = Find(rom, kBulbasaur, sizeof kBulbasaur);
    if (stats == SIZE_MAX || stats + (size_t)art.dex * 28 > rom.size()) return false;
    const uint8_t* entry = &rom[stats + (size_t)(art.dex - 1) * 28];
    if (entry[0] != art.dex) return false;
    const uint8_t sizeByte = entry[10];
    const uint16_t pic = (uint16_t)(entry[11] | (entry[12] << 8));
    if (pic < 0x4000 || pic >= 0x8000) return false;

    // PokedexOrder starts Rhydon, Kangaskhan, Nidoran♂, Clefairy, Spearow, Voltorb, Nidoking, Slowbro
    static const uint8_t kOrder[] = { 112, 115, 32, 35, 21, 100, 34, 80 };
    const size_t order = Find(rom, kOrder, sizeof kOrder);
    if (order == SIZE_MAX) return false;
    int index = 0;
    for (int i = 0; i < 190 && order + i < rom.size(); i++) {
        if (rom[order + i] == art.dex) {
            index = i + 1;
            break;
        }
    }
    if (index == 0) return false;
    int tw = 0, th = 0;
    std::vector<uint8_t> planes[2];
    bool found = false;
    for (const BankRule& rule : FindBankRules(rom)) {
        const size_t at = (size_t)rule.Bank((uint8_t)index) * 0x4000 + (pic - 0x4000);
        if (at < rom.size() && rom[at] == sizeByte && Uncompress(rom, at, tw, th, planes)) {
            found = true;
            break;
        }
    }
    if (!found) return false;
    art.width = tw * 8;
    art.height = th * 8;
    art.shade.resize((size_t)art.width * art.height);
    for (int y = 0; y < art.height; y++) {
        for (int x = 0; x < art.width; x++) {
            const int i = (x / 8) * art.height + y, b = 7 - (x & 7);
            art.shade[(size_t)y * art.width + x] = (uint8_t)(((planes[0][i] >> b) & 1) | (((planes[1][i] >> b) & 1) << 1));
        }
    }

    // MonsterPalettes: MissingNo. (PAL_MEWMON), then Bulbasaur..Blastoise; SuperPalettes (4 RGB555 each) follow its 152
    static const uint8_t kMonPals[] = { 0x10, 0x16, 0x16, 0x16, 0x12, 0x12, 0x12, 0x13, 0x13, 0x13 };
    const size_t pals = Find(rom, kMonPals, sizeof kMonPals);
    if (pals != SIZE_MAX) {
        const size_t pal = pals + 152 + (size_t)rom[pals + art.dex] * 8;
        if (rom[pals + art.dex] < 0x40 && pal + 8 <= rom.size()) {
            for (int k = 0; k < 4; k++) art.rgb[k] = Rgb555((uint16_t)(rom[pal + 2 * k] | (rom[pal + 2 * k + 1] << 8)));
            art.romPalette = true;
        }
    }
    return true;
}

} // namespace Port
