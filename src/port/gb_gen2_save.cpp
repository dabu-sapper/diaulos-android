#include "gb_gen2_save.h"
#include "gb_jp_save.h"
#include "gb_kr_names.h"
#include <algorithm>
#include <cstdio>
#include <cstring>

namespace Port {
namespace {
#include "gb_gen2_names.inc"

constexpr uint8_t kEnd = 0x50;
constexpr uint8_t kEggSpecies = 0xFD;

struct Gen2Copy { uint16_t cart, intl, length; };
struct Gen2Name { uint16_t cart, intl; uint8_t cartLength, intlLength, maxChars; };
// One side's save layout (offsets in battery RAM).
struct Gen2Side {
    uint16_t gameData, gameDataEnd, checksum, checkValue1, checkValue2, curBox, boxNames, party, currentBox;
    int boxCount;
    uint16_t boxes[14];
    uint16_t magikarp;
    int magikarpInMm;
    int mailAuthorOffset;
    uint16_t mails[32];
    uint16_t backupOptions, rtcFlags, luckyNumber;
};
struct Gen2Pair {
    Gen2Side cart, intl;
    const Gen2Copy* copies;
    size_t copyCount;
    const Gen2Name* names;
    size_t nameCount;
};
#include "gb_gen2_layouts.inc"

constexpr int kBoxMonSize = 32, kPartyMonSize = 48;
constexpr int kIntlNameLength = 11, kIntlBoxCap = 20, kIntlBoxNameLength = 9;

// ---- what differs between the foreign games ----
struct Foreign {
    const Gen2Pair* pair;
    int nameLength;  // bytes of a name field (with its terminator)
    int boxCap;      // Pokémon per box
    const uint8_t* speciesName(int species) const { return speciesNames + (species - 1) * speciesNameLength; }
    const uint8_t* speciesNames;
    int speciesNameLength;
    std::vector<uint8_t> eggName;
};

const Foreign& ForeignOf(Gen2Foreign kind) {
    static const Foreign japanese{&kJapaneseGoldSilver, 6, 30, &kGen2SpeciesNameJp[0][0], 5, {0x8F, 0x9D, 0x09}}; // タマゴ
    switch (kind) {
        default: return japanese;
    }
}

// A cartridge name (up to 'length' bytes) as an international one of at most maxChars letters.
std::array<uint8_t, 11> NameToIntl(const Foreign&, const uint8_t* name, int length, int maxChars) {
    uint8_t buffer[11];
    memset(buffer, kEnd, sizeof buffer);
    memcpy(buffer, name, std::min(length, 10));
    return JapaneseNameToInternational(buffer, maxChars);
}
// An international name in the cartridge's character set, 'length' bytes.
std::vector<uint8_t> NameFromIntl(const Foreign&, const uint8_t* intl, int length) {
    const auto j = InternationalNameToJapanese(intl);
    std::vector<uint8_t> out(static_cast<size_t>(length), kEnd);
    std::copy(j.begin(), j.begin() + std::min<int>(length, 6), out.begin());
    return out;
}

bool SameName(const uint8_t* a, const uint8_t* b, int n) {
    for (int i = 0; i < n; i++) {
        if (a[i] != b[i]) return false;
        if (a[i] == kEnd) return true;
    }
    return true;
}

uint16_t Sum16(const uint8_t* p, size_t n) {
    uint16_t sum = 0;
    while (n--) sum = static_cast<uint16_t>(sum + *p++);
    return sum;
}
bool ChecksumValid(const uint8_t* ram, const Gen2Side& s) {
    const uint16_t sum = Sum16(ram + s.gameData, s.gameDataEnd - s.gameData);
    return ram[s.checksum] == (sum & 0xFF) && ram[s.checksum + 1] == (sum >> 8);
}
void SetChecksum(uint8_t* ram, const Gen2Side& s) {
    const uint16_t sum = Sum16(ram + s.gameData, s.gameDataEnd - s.gameData);
    ram[s.checksum] = static_cast<uint8_t>(sum);
    ram[s.checksum + 1] = static_cast<uint8_t>(sum >> 8);
}

// ---- Pokémon lists ----
struct Mon {
    uint8_t listSpecies = 0;
    uint8_t data[kPartyMonSize] = {};
    std::vector<uint8_t> ot, nick;
};
using MonList = std::vector<Mon>;

MonList ReadList(const uint8_t* p, int cap, int monSize, int nameLength) {
    MonList list;
    const int count = p[0] <= cap ? p[0] : 0;
    const uint8_t* mons = p + 1 + cap + 1;
    const uint8_t* ots = mons + cap * monSize;
    const uint8_t* nicks = ots + cap * nameLength;
    for (int i = 0; i < count; i++) {
        Mon m;
        m.listSpecies = p[1 + i];
        memcpy(m.data, mons + i * monSize, monSize);
        m.ot.assign(ots + i * nameLength, ots + (i + 1) * nameLength);
        m.nick.assign(nicks + i * nameLength, nicks + (i + 1) * nameLength);
        list.push_back(std::move(m));
    }
    return list;
}
void WriteList(uint8_t* p, int cap, int monSize, int nameLength, const MonList& list) {
    const int count = std::min<int>(static_cast<int>(list.size()), cap);
    p[0] = static_cast<uint8_t>(count);
    uint8_t* mons = p + 1 + cap + 1;
    uint8_t* ots = mons + cap * monSize;
    uint8_t* nicks = ots + cap * nameLength;
    for (int i = 0; i < count; i++) {
        p[1 + i] = list[i].listSpecies;
        memcpy(mons + i * monSize, list[i].data, monSize);
        memcpy(ots + i * nameLength, list[i].ot.data(), nameLength);
        memcpy(nicks + i * nameLength, list[i].nick.data(), nameLength);
    }
    p[1 + count] = 0xFF;
}

int Species(const Mon& m) { return m.data[0] >= 1 && m.data[0] <= 251 ? m.data[0] : 0; }
// Species, OT ID, experience, DVs and the presented names: what identifies a Pokémon however Stadium moves it.
std::string MonKey(const Mon& m) {
    std::string key(reinterpret_cast<const char*>(m.data), 1);
    key.append(reinterpret_cast<const char*>(m.data + 6), 5);
    key.append(reinterpret_cast<const char*>(m.data + 21), 2);
    key.append(m.nick.begin(), m.nick.end());
    key.append(m.ot.begin(), m.ot.end());
    return key;
}
std::string NameKey(const std::vector<uint8_t>& n) { return std::string(n.begin(), n.end()); }

std::vector<uint8_t> IntlBytes(const std::array<uint8_t, 11>& a) { return std::vector<uint8_t>(a.begin(), a.end()); }
std::vector<uint8_t> IntlText(const char* ascii) {
    std::vector<uint8_t> out(kIntlNameLength, kEnd);
    EncodeInternationalText(ascii, out.data(), kIntlNameLength - 1);
    return out;
}

Mon MonToIntl(const Foreign& f, const Mon& cart, Gen2SaveMap& map) {
    Mon m = cart;
    const int species = Species(cart);
    if (cart.listSpecies == kEggSpecies) {
        m.nick = IntlText("EGG");
    } else if (species && SameName(cart.nick.data(), f.speciesName(species), f.speciesNameLength) &&
               (std::find(f.speciesName(species), f.speciesName(species) + f.speciesNameLength, kEnd) !=
                    f.speciesName(species) + f.speciesNameLength ||
                static_cast<int>(cart.nick.size()) <= f.speciesNameLength || cart.nick[f.speciesNameLength] == kEnd)) {
        m.nick.assign(kIntlNameLength, kEnd);
        memcpy(m.nick.data(), kGen2SpeciesNameIntl[species - 1], 10);
    } else {
        m.nick = IntlBytes(NameToIntl(f, cart.nick.data(), f.nameLength, 10));
    }
    m.ot = IntlBytes(NameToIntl(f, cart.ot.data(), f.nameLength, 7));
    std::vector<uint8_t> names = cart.nick;
    names.insert(names.end(), cart.ot.begin(), cart.ot.end());
    map.mons.emplace(MonKey(m), names);
    map.nicks.emplace(NameKey(m.nick), cart.nick);
    map.ots.emplace(NameKey(m.ot), cart.ot);
    return m;
}

Mon MonFromIntl(const Foreign& f, const Mon& intl, const Gen2SaveMap& map) {
    Mon m = intl;
    const auto known = map.mons.find(MonKey(intl));
    if (known != map.mons.end()) {
        m.nick.assign(known->second.begin(), known->second.begin() + f.nameLength);
        m.ot.assign(known->second.begin() + f.nameLength, known->second.end());
        return m;
    }
    const int species = Species(intl);
    if (auto n = map.nicks.find(NameKey(intl.nick)); n != map.nicks.end()) {
        m.nick = n->second;
    } else if (intl.listSpecies == kEggSpecies) {
        m.nick.assign(f.nameLength, kEnd);
        std::copy(f.eggName.begin(), f.eggName.end(), m.nick.begin());
    } else if (species && SameName(intl.nick.data(), kGen2SpeciesNameIntl[species - 1], 10)) {
        m.nick.assign(f.nameLength, kEnd);
        memcpy(m.nick.data(), f.speciesName(species), std::min(f.speciesNameLength, f.nameLength - 1));
    } else {
        m.nick = NameFromIntl(f, intl.nick.data(), f.nameLength);
        if (m.nick[0] == kEnd && species) memcpy(m.nick.data(), f.speciesName(species), std::min(f.speciesNameLength, f.nameLength - 1));
    }
    if (auto o = map.ots.find(NameKey(intl.ot)); o != map.ots.end()) m.ot = o->second;
    else m.ot = NameFromIntl(f, intl.ot.data(), f.nameLength);
    return m;
}

// ---- box names and mail ----
// The Japanese games' default box name ボックスN (N a full-width digit) is presented as the international BOXN.
bool DefaultJapaneseBoxName(const uint8_t* name, int& number) {
    static const uint8_t prefix[4] = {0x1C, 0xAC, 0x87, 0x8C}; // ボ ッ ク ス
    if (memcmp(name, prefix, 4) != 0 || name[4] < 0xF7 || name[4] > 0xFF || name[5] != kEnd) return false;
    number = name[4] - 0xF6;
    return true;
}

void MailToIntl(const Foreign& f, const uint8_t* cart, uint8_t* intl, const Gen2Pair& p) {
    // message: up to two lines of 16 letters, separated by 0x4E
    std::string text = JapaneseTextToRomaji(cart, p.cart.mailAuthorOffset);
    const size_t br = text.find('\n');
    std::string line1 = br == std::string::npos ? text : text.substr(0, br);
    std::string line2 = br == std::string::npos ? std::string() : text.substr(br + 1);
    if (br == std::string::npos && line1.size() > 16) {
        line2 = line1.substr(16);
        line1.resize(16);
    }
    memset(intl, kEnd, p.intl.mailAuthorOffset);
    const size_t n1 = EncodeInternationalText(line1, intl, 16);
    if (n1 < 16) intl[n1] = kEnd;
    intl[16] = 0x4E;
    EncodeInternationalText(line2, intl + 17, 16);
    // author, author ID, species, type
    const int cartAuthor = f.nameLength - 1, intlAuthor = kIntlNameLength - 1;
    const auto author = NameToIntl(f, cart + p.cart.mailAuthorOffset, cartAuthor, 7);
    memcpy(intl + p.intl.mailAuthorOffset, author.data(), intlAuthor);
    memcpy(intl + p.intl.mailAuthorOffset + intlAuthor, cart + p.cart.mailAuthorOffset + cartAuthor, 4);
}

void MailFromIntl(const Foreign& f, const uint8_t* intl, uint8_t* cart, const Gen2Pair& p) {
    std::string text = InternationalTextToAscii(intl, 16);
    const std::string line2 = InternationalTextToAscii(intl + 17, 16);
    if (!line2.empty()) text += "\n" + line2;
    const std::vector<uint8_t> kana = RomajiToJapanese(text, static_cast<size_t>(p.cart.mailAuthorOffset - 1));
    memset(cart, kEnd, p.cart.mailAuthorOffset);
    std::copy(kana.begin(), kana.end(), cart);
    const int cartAuthor = f.nameLength - 1, intlAuthor = kIntlNameLength - 1;
    const auto author = NameFromIntl(f, intl + p.intl.mailAuthorOffset, cartAuthor);
    memcpy(cart + p.cart.mailAuthorOffset, author.data(), cartAuthor);
    memcpy(cart + p.cart.mailAuthorOffset + cartAuthor, intl + p.intl.mailAuthorOffset + intlAuthor, 4);
}

bool Changed(const uint8_t* view, const Gen2SaveMap& map, size_t offset, size_t length) {
    return map.presented.size() < offset + length || memcmp(view + offset, map.presented.data() + offset, length) != 0;
}

int IntlBoxListSize() { return 1 + kIntlBoxCap + 1 + kIntlBoxCap * (kBoxMonSize + 2 * kIntlNameLength); }

} // namespace

Gen2Foreign DetectForeignGen2(const uint8_t* rom, size_t size) {
    if (size < 0x150) return Gen2Foreign::None;
    const char* title = reinterpret_cast<const char*>(rom + 0x134);
    const bool goldSilver = memcmp(title, "POKEMON_GLD", 11) == 0 || memcmp(title, "POKEMON_SLV", 11) == 0;
    if (goldSilver && rom[0x142] == 'J' && rom[0x14A] == 0 && rom[0x149] == 3) return Gen2Foreign::JapaneseGoldSilver;
    return Gen2Foreign::None;
}

std::vector<uint8_t> OverseasGen2RomImage(const std::vector<uint8_t>& rom) {
    std::vector<uint8_t> image = rom;
    image[0x14A] = 1;
    uint8_t header = 0;
    for (int i = 0x134; i <= 0x14C; i++) header = static_cast<uint8_t>(header - image[i] - 1);
    image[0x14D] = header;
    uint16_t global = 0;
    for (size_t i = 0; i < image.size(); i++)
        if (i != 0x14E && i != 0x14F) global = static_cast<uint16_t>(global + image[i]);
    image[0x14E] = static_cast<uint8_t>(global >> 8);
    image[0x14F] = static_cast<uint8_t>(global);
    return image;
}

void ForeignGen2ToInternational(Gen2Foreign kind, const uint8_t* cartRam, size_t cartSize, uint8_t* view, Gen2SaveMap& map) {
    const Foreign& f = ForeignOf(kind);
    const Gen2Pair& p = *f.pair;
    map = Gen2SaveMap{};
    map.kind = kind;
    memset(view, 0, kGen2ViewSize);
    if (cartSize < 0x8000) return;
    // The game loads its backup copy when the main one is damaged; so does the view.
    std::vector<uint8_t> source(cartRam, cartRam + cartSize);
    const size_t mainLength = p.cart.checkValue2 + 1 - 0x2000;
    if (!ChecksumValid(source.data(), p.cart) && p.cart.backupOptions) {
        Gen2Side backup = p.cart;
        const int delta = p.cart.backupOptions - 0x2000;
        backup.gameData += delta; backup.gameDataEnd += delta; backup.checksum += delta;
        if (ChecksumValid(source.data(), backup)) {
            memcpy(source.data() + 0x2000, source.data() + p.cart.backupOptions, mainLength);
            map.usedBackup = true;
        }
    }
    const uint8_t* cart = source.data();

    for (size_t i = 0; i < p.copyCount; i++) memcpy(view + p.copies[i].intl, cart + p.copies[i].cart, p.copies[i].length);
    for (size_t i = 0; i < p.nameCount; i++) {
        const Gen2Name& n = p.names[i];
        const auto intl = NameToIntl(f, cart + n.cart, n.cartLength, n.maxChars);
        memset(view + n.intl, kEnd, n.intlLength);
        memcpy(view + n.intl, intl.data(), std::min<int>(n.intlLength, 11));
    }
    view[p.intl.checkValue1] = cart[p.cart.checkValue1];
    view[p.intl.checkValue2] = cart[p.cart.checkValue2];
    view[p.intl.rtcFlags] = cart[p.cart.rtcFlags];
    memcpy(view + p.intl.luckyNumber, cart + p.cart.luckyNumber, 3);

    // Magikarp record: millimetres (big-endian) -> feet and inches
    if (p.cart.magikarpInMm && !p.intl.magikarpInMm) {
        const int mm = (cart[p.cart.magikarp] << 8) | cart[p.cart.magikarp + 1];
        const int inches = (mm * 10 + 127) / 254;
        view[p.intl.magikarp] = static_cast<uint8_t>(inches / 12);
        view[p.intl.magikarp + 1] = static_cast<uint8_t>(inches % 12);
    }

    // party
    MonList party;
    for (const auto& m : ReadList(cart + p.cart.party, 6, kPartyMonSize, f.nameLength)) party.push_back(MonToIntl(f, m, map));
    WriteList(view + p.intl.party, 6, kPartyMonSize, kIntlNameLength, party);

    // boxes: the current one lives in sBox, the others in their bank slots
    const int current = cart[p.cart.curBox] < p.cart.boxCount ? cart[p.cart.curBox] : 0;
    MonList boxes[14];
    for (int b = 0; b < p.cart.boxCount; b++) {
        const uint8_t* list = b == current ? cart + p.cart.currentBox : cart + p.cart.boxes[b];
        const MonList cartBox = ReadList(list, f.boxCap, kBoxMonSize, f.nameLength);
        for (size_t i = 0; i < cartBox.size(); i++) {
            const Mon m = MonToIntl(f, cartBox[i], map);
            if (i < static_cast<size_t>(kIntlBoxCap)) boxes[b].push_back(m);
            else boxes[p.cart.boxCount + b / 2].push_back(m);
        }
        if (b % 2 == 0) map.overflowSplit[b / 2] = static_cast<int>(boxes[p.cart.boxCount + b / 2].size());
    }
    view[p.intl.curBox] = static_cast<uint8_t>(current);
    for (int k = 0; k < p.intl.boxCount; k++) WriteList(view + p.intl.boxes[k], kIntlBoxCap, kBoxMonSize, kIntlNameLength, boxes[k]);
    WriteList(view + p.intl.currentBox, kIntlBoxCap, kBoxMonSize, kIntlNameLength, boxes[current]);

    // box names
    for (int k = 0; k < p.intl.boxCount; k++) {
        uint8_t* out = view + p.intl.boxNames + k * kIntlBoxNameLength;
        memset(out, kEnd, kIntlBoxNameLength);
        char text[16];
        int number;
        if (k < p.cart.boxCount) {
            const uint8_t* name = cart + p.cart.boxNames + k * kIntlBoxNameLength;
            if (DefaultJapaneseBoxName(name, number)) {
                snprintf(text, sizeof text, "BOX%d", number);
                EncodeInternationalText(text, out, kIntlBoxNameLength - 1);
            } else {
                const auto n = NameToIntl(f, name, kIntlBoxNameLength, kIntlBoxNameLength - 1);
                memcpy(out, n.data(), kIntlBoxNameLength - 1);
            }
        } else {
            const int first = 2 * (k - p.cart.boxCount) + 1;
            if (first + 1 <= p.cart.boxCount) snprintf(text, sizeof text, "BOX%d&%d", first, first + 1);
            else snprintf(text, sizeof text, "BOX%d-2", first);
            EncodeInternationalText(text, out, kIntlBoxNameLength - 1);
        }
    }

    // mail
    for (int i = 0; i < 32; i++) MailToIntl(f, cart + p.cart.mails[i], view + p.intl.mails[i], p);

    if (ChecksumValid(cart, p.cart)) {
        SetChecksum(view, p.intl);
    } else {
        SetChecksum(view, p.intl);
        view[p.intl.checksum] ^= 0xFF; // damaged on the cartridge: damaged in the view
    }
    map.presented.assign(view, view + kGen2ViewSize);
}

void InternationalToForeignGen2(const uint8_t* view, uint8_t* cart, size_t cartSize, const Gen2SaveMap& map) {
    if (map.kind == Gen2Foreign::None || cartSize < 0x8000) return;
    const Foreign& f = ForeignOf(map.kind);
    const Gen2Pair& p = *f.pair;
    const size_t mainLength = p.cart.checkValue2 + 1 - 0x2000;
    const bool mainChanged = Changed(view, map, 0x2000, p.intl.checkValue2 + 1 - 0x2000);
    if (mainChanged && map.usedBackup) {
        memcpy(cart + 0x2000, cart + p.cart.backupOptions, mainLength); // the view showed the backup: start from it
    }
    bool any = false;

    for (size_t i = 0; i < p.copyCount; i++) {
        const Gen2Copy& c = p.copies[i];
        if (Changed(view, map, c.intl, c.length)) { memcpy(cart + c.cart, view + c.intl, c.length); any = true; }
    }
    for (size_t i = 0; i < p.nameCount; i++) {
        const Gen2Name& n = p.names[i];
        if (!Changed(view, map, n.intl, n.intlLength)) continue;
        const auto bytes = NameFromIntl(f, view + n.intl, n.cartLength);
        memcpy(cart + n.cart, bytes.data(), n.cartLength);
        any = true;
    }
    if (Changed(view, map, p.intl.rtcFlags, 1)) { cart[p.cart.rtcFlags] = view[p.intl.rtcFlags]; }
    if (Changed(view, map, p.intl.luckyNumber, 3)) { memcpy(cart + p.cart.luckyNumber, view + p.intl.luckyNumber, 3); }
    if (p.cart.magikarpInMm && !p.intl.magikarpInMm && Changed(view, map, p.intl.magikarp, 2)) {
        const int mm = (view[p.intl.magikarp] * 12 + view[p.intl.magikarp + 1]) * 254 / 10;
        cart[p.cart.magikarp] = static_cast<uint8_t>(mm >> 8);
        cart[p.cart.magikarp + 1] = static_cast<uint8_t>(mm);
        any = true;
    }

    // party
    const int partySize = 1 + 6 + 1 + 6 * (kPartyMonSize + 2 * kIntlNameLength);
    if (Changed(view, map, p.intl.party, partySize)) {
        MonList party;
        for (const auto& m : ReadList(view + p.intl.party, 6, kPartyMonSize, kIntlNameLength)) party.push_back(MonFromIntl(f, m, map));
        WriteList(cart + p.cart.party, 6, kPartyMonSize, f.nameLength, party);
        any = true;
    }

    // boxes: rebuilt when any box changed (Stadium writes the bank slots; sBox is the GB game's copy of the current one)
    bool boxesChanged = Changed(view, map, p.intl.curBox, 1);
    for (int k = 0; k < p.intl.boxCount && !boxesChanged; k++) boxesChanged = Changed(view, map, p.intl.boxes[k], IntlBoxListSize());
    const int intlCurrent = view[p.intl.curBox] < p.intl.boxCount ? view[p.intl.curBox] : 0;
    if (!boxesChanged && Changed(view, map, p.intl.currentBox, IntlBoxListSize())) boxesChanged = true;
    if (boxesChanged) {
        MonList boxes[14];
        for (int k = 0; k < p.intl.boxCount; k++) {
            // the current box: the bank slot if Stadium changed it, else sBox (the same Pokémon unless Stadium wrote it)
            const bool useCurrent = k == intlCurrent && !Changed(view, map, p.intl.boxes[k], IntlBoxListSize());
            const uint8_t* list = useCurrent ? view + p.intl.currentBox : view + p.intl.boxes[k];
            for (const auto& m : ReadList(list, kIntlBoxCap, kBoxMonSize, kIntlNameLength)) boxes[k].push_back(MonFromIntl(f, m, map));
        }
        MonList cartBoxes[14];
        for (int b = 0; b < p.cart.boxCount; b++) cartBoxes[b] = boxes[b];
        for (int j = 0; p.cart.boxCount + j < p.intl.boxCount; j++) {
            const MonList& extra = boxes[p.cart.boxCount + j];
            MonList& a = cartBoxes[2 * j];
            const bool hasB = 2 * j + 1 < p.cart.boxCount;
            MonList dummy;
            MonList& b = hasB ? cartBoxes[2 * j + 1] : dummy;
            const size_t roomA = f.boxCap - std::min<size_t>(a.size(), f.boxCap);
            const size_t roomB = hasB ? f.boxCap - std::min<size_t>(b.size(), f.boxCap) : 0;
            const size_t split = map.overflowSplit[j] < 0 ? extra.size() : static_cast<size_t>(map.overflowSplit[j]);
            size_t toA = std::min<size_t>({split, extra.size(), roomA});
            if (extra.size() - toA > roomB) toA = std::min(extra.size(), roomA);
            a.insert(a.end(), extra.begin(), extra.begin() + toA);
            b.insert(b.end(), extra.begin() + toA, extra.begin() + std::min(extra.size(), toA + roomB));
        }
        const int current = intlCurrent < p.cart.boxCount ? intlCurrent : cart[p.cart.curBox] % p.cart.boxCount;
        cart[p.cart.curBox] = static_cast<uint8_t>(current);
        for (int b = 0; b < p.cart.boxCount; b++) WriteList(cart + p.cart.boxes[b], f.boxCap, kBoxMonSize, f.nameLength, cartBoxes[b]);
        WriteList(cart + p.cart.currentBox, f.boxCap, kBoxMonSize, f.nameLength, cartBoxes[current]);
        any = true;
    }

    // box names Stadium renamed
    for (int k = 0; k < p.cart.boxCount; k++) {
        const size_t at = p.intl.boxNames + k * kIntlBoxNameLength;
        if (!Changed(view, map, at, kIntlBoxNameLength)) continue;
        uint8_t name[11];
        memset(name, kEnd, sizeof name);
        memcpy(name, view + at, kIntlBoxNameLength);
        uint8_t* out = cart + p.cart.boxNames + k * kIntlBoxNameLength;
        const std::string text = InternationalTextToAscii(name, kIntlBoxNameLength);
        if (text.size() == 4 && text.compare(0, 3, "BOX") == 0 && text[3] >= '1' && text[3] <= '9') {
            static const uint8_t prefix[4] = {0x1C, 0xAC, 0x87, 0x8C}; // ボックス
            memset(out, kEnd, kIntlBoxNameLength);
            memcpy(out, prefix, 4);
            out[4] = static_cast<uint8_t>(0xF6 + (text[3] - '0'));
        } else {
            const auto bytes = NameFromIntl(f, name, kIntlBoxNameLength);
            memcpy(out, bytes.data(), kIntlBoxNameLength);
        }
        any = true;
    }

    // mail Stadium wrote
    const int intlMailSize = p.intl.mailAuthorOffset + kIntlNameLength - 1 + 4;
    for (int i = 0; i < 32; i++) {
        if (!Changed(view, map, p.intl.mails[i], intlMailSize)) continue;
        MailFromIntl(f, view + p.intl.mails[i], cart + p.cart.mails[i], p);
    }

    // checksums and the backup copy. A view whose checksum Stadium left wrong (or broke on purpose) leaves the
    // cartridge's wrong too.
    (void)any;
    if (mainChanged) {
        cart[p.cart.checkValue1] = view[p.intl.checkValue1];
        cart[p.cart.checkValue2] = view[p.intl.checkValue2];
        SetChecksum(cart, p.cart);
        if (!ChecksumValid(view, p.intl)) cart[p.cart.checksum] ^= 0xFF;
        if (p.cart.backupOptions) memcpy(cart + p.cart.backupOptions, cart + 0x2000, mainLength);
    }
}

} // namespace Port
