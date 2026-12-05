// Battle cross-check hooks against the original game in ares (tools/ares_ref/ares_ref.cpp, namespace xcheck: the same
// rules at the same places). All off unless their PORT_* switch is set.
//
// PORT_XCHECK_RNG=<seed>: the battle's random numbers seeded alike on both sides. The battle's only entropy is the
//   osGetCount() that Battle_InitState stores as the seed of its random byte buffer; with a seed that call gets a
//   splitmix64 value instead. The COM's pre-battle choices reseed the resident LCG from osGetCount() too (its team
//   pick, fragment81 func_84302148; its order and lead, fragment80 func_842033EC with guRandom): those calls get
//   splitmix64 values as well, and guRandom restarts first. Pokémon Quiz (fragment45 func_8AB04210) seeds the LCG that
//   orders its questions from osGetCount() too: with a seed it gets a splitmix64 value (stream 3). The presentation draws from guRandom (particles) and from the resident LCG
//   func_8003570C (D_80124D50: camera presets); both restart at each battle's start and at each move's presentation.
//   Mini-games: the Mini-Game Park select screen (fragment63 func_87E01424, stream 4), Furret's Frolic (func_86202AC4,
//   stream 5) and Rampage Rolling (func_86405CB4, stream 6) seed the LCG from osGetTime(): with a seed they get
//   splitmix64 values, and both generators restart when a mini-game's fragment is mapped (Port_XcheckFragmentMapped).
// PORT_XCHECK=<file>: the seeds drawn ("R <function> <call> 0 <value>"), battle starts ("B") and move presentations
//   ("A side=<n>"), as ares_ref's ARES_REF_XCHECK (frame numbers differ: the port's are route frames).
// PORT_XCHECK_MOVES1 / PORT_XCHECK_MOVES2=<m1>,<m2>,<m3>,<m4>: every Pokémon of side 1 (1P) / 2 gets these moves (move
//   ids, 0 = none; PP 5 each) when the battle starts (tools/move_anim: the move under test on 1P, Splash on the COM).
// PORT_XCHECK_HIT=1: every move hits: the accuracy roll of the hit check (func_84125080 in func_841284A4) counts as 0,
//   the lowest roll (it is still drawn, so the random numbers after it stay the same). Moves that fail for another
//   reason (Dream Eater on an awake target, a one-hit KO against a higher level) still fail.
// PORT_RETRACES=<file> (ares_ref's ARES_REF_RETRACES; run.py sets both for @rng routes): the console's timing in
//   mini-games replayed. func_80002014 returns how many retraces the last game frame took: 2 on the port, more on the
//   N64 when a frame ran late; the game scales animations and timers by it (func_80008970). The console also spends
//   ~40 frames' time loading a mini-game, which the port does not need. Both shift which game frame a press or a
//   picture lands on, and with it which frame's random numbers an animation event draws. From each mini-game fragment
//   (and the battle engine's, fragment79: ares lags in heavy move animations such as Whirlpool) mapped on, each display frame (func_800017F8) takes as many retraces as ares's same frame did, and ends no sooner
//   after the mapping (in route frames) than ares's did (Port_ReplayRetraces / Port_ReplayBehind), until the
//   recording runs out.
// Sync events (PORT_SYNC, os_devices.cpp): "cmd" when the engine asks for 1P's action (the command menu comes up),
// "move" when a move's presentation starts ("<user> used <move>!", func_841125F4 set 2; the animation follows),
// "anim1" when its user is 1P's.
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "DiaulosPort.h"

uint64_t Port_RouteTick(void); // os_devices.cpp: the route frame
extern unsigned int D_80124D50; // func_8003570C's state (game/src/36300.c)

static struct {
    int init, force, hit;
    uint32_t seed;
    FILE* out;
    uint32_t calls[8];
    uint8_t moves[2][4];
    int haveMoves[2];
    char* retraces; // PORT_RETRACES's text: "G <id>" lines, each followed by "<retraces>,<VI frames>" items
    size_t retracesLen, retracesPos;
    int retracesOn;
    uint64_t retracesStart, retracesTarget; // route frame of the mapping; ares's VI frames from it to this frame's end
} g;

static void ParseMoves(const char* s, uint8_t* moves, int* have) {
    int n = 0;
    if (s == NULL) return;
    while (*s && n < 4) {
        char* end;
        moves[n++] = (uint8_t)strtoul(s, &end, 0);
        s = *end == ',' ? end + 1 : end;
        if (end == s && *s) break;
    }
    *have = 1;
}

static void Init(void) {
    const char* v;
    if (g.init) return;
    g.init = 1;
    if ((v = getenv("PORT_XCHECK_RNG")) != NULL) {
        g.force = 1;
        g.seed = (uint32_t)strtoul(v, NULL, 0);
    }
    if ((v = getenv("PORT_XCHECK")) != NULL) g.out = fopen(v, "w");
    g.hit = (v = getenv("PORT_XCHECK_HIT")) != NULL && *v && *v != '0';
    ParseMoves(getenv("PORT_XCHECK_MOVES1"), g.moves[0], &g.haveMoves[0]);
    ParseMoves(getenv("PORT_XCHECK_MOVES2"), g.moves[1], &g.haveMoves[1]);
    if ((v = getenv("PORT_RETRACES")) != NULL) {
        FILE* f = fopen(v, "rb");
        if (f != NULL) {
            fseek(f, 0, SEEK_END);
            g.retracesLen = (size_t)ftell(f);
            fseek(f, 0, SEEK_SET);
            g.retraces = malloc(g.retracesLen + 1);
            g.retracesLen = fread(g.retraces, 1, g.retracesLen, f);
            g.retraces[g.retracesLen] = 0;
            fclose(f);
        } else {
            fprintf(stderr, "[xcheck] PORT_RETRACES: cannot read %s\n", v);
        }
    }
}

// a mini-game's fragment was mapped: replay what ares recorded after its next "G <id>" line
static void StartRetraces(unsigned int id) {
    char* line = g.retraces != NULL ? strstr(g.retraces + g.retracesPos, "G ") : NULL;
    if (g.retracesOn) fprintf(stderr, "[xcheck] PORT_RETRACES: another mini-game mapped before the recording ran out\n");
    g.retracesOn = 0;
    if (line == NULL) return;
    if (strtoul(line + 2, NULL, 0) != id)
        fprintf(stderr, "[xcheck] PORT_RETRACES: fragment %u mapped, ares's next was %lu\n", id, strtoul(line + 2, NULL, 0));
    line = strchr(line, '\n');
    if (line == NULL) return;
    g.retracesPos = (size_t)(line + 1 - g.retraces);
    g.retracesStart = Port_RouteTick();
    g.retracesTarget = 0;
    g.retracesOn = 1;
}

// the display worker finished a frame that took <retraces>: the count ares's same frame took (the game reads it)
unsigned char Port_ReplayRetraces(unsigned char retraces) {
    char* p;
    char* end;
    unsigned long count, delta;
    Init();
    if (!g.retracesOn) return retraces;
    p = g.retraces + g.retracesPos;
    count = strtoul(p, &end, 10);
    if (end == p || *end != ',') { // the end of this mini-game's recording
        g.retracesOn = 0;
        fprintf(stderr, "[xcheck] PORT_RETRACES: recording ran out\n");
        return retraces;
    }
    p = end + 1;
    delta = strtoul(p, &end, 10);
    while (*end == ' ') end++;
    g.retracesPos = (size_t)(end - g.retraces);
    g.retracesTarget += delta;
    return (unsigned char)count;
}

// nonzero while the frame Port_ReplayRetraces just gave ends sooner after the mapping than ares's did: the display
// worker waits for another retrace
int Port_ReplayBehind(void) {
    return g.retracesOn && Port_RouteTick() - g.retracesStart < g.retracesTarget;
}

// splitmix64 of (seed, function, call index): identical in tools/ares_ref (streamValue)
static uint32_t StreamValue(uint32_t seed, uint32_t key, uint32_t k) {
    uint64_t z = ((uint64_t)seed << 32) ^ ((uint64_t)key << 24) ^ k;
    z += 0x9E3779B97F4A7C15ull;
    z = (z ^ (z >> 30)) * 0xBF58476D1CE4E5B9ull;
    z = (z ^ (z >> 27)) * 0x94D049BB133111EBull;
    return (uint32_t)(z ^ (z >> 31));
}

// the presentation's random numbers restart (a battle's or a move's start), as ares_ref's restartEffects
static void RestartEffects(void) {
    Port_GuRandomSeed(174823885);
    D_80124D50 = StreamValue(g.seed, 0xFF, 0);
}

int Port_XcheckForcingRandom(void) {
    Init();
    return g.force;
}

// the hit check's accuracy roll (func_841284A4): 0 when every move must hit (PORT_XCHECK_HIT)
unsigned int Port_XcheckAccuracyRoll(unsigned int roll) {
    Init();
    if (g.hit && g.out) fprintf(g.out, "H %u\n", roll), fflush(g.out);
    return g.hit ? 0 : roll;
}

void Port_XcheckBattleStart(void) {
    Init();
    memset(g.calls, 0, sizeof g.calls);
    if (g.force) RestartEffects();
    if (g.out) fprintf(g.out, "B\n"), fflush(g.out);
}

unsigned int Port_XcheckOsGetCount(int fn, const char* name, unsigned int count) {
    uint32_t v;
    Init();
    if (!g.force || fn < 0 || fn >= 8) return count;
    if (fn >= 1) RestartEffects(); // the COM's pre-battle reseeds also draw guRandom (func_842033EC): restart it alike
    v = StreamValue(g.seed, (uint32_t)fn << 16, g.calls[fn]);
    if (g.out) fprintf(g.out, "R %s %u 0 %u\n", name, g.calls[fn], v), fflush(g.out);
    g.calls[fn]++;
    if (fn >= 5) Port_SyncEvent("seed"); // a mini-game's own seed (not the menu's, fn 4): sync:seed in a route
    return v;
}

// teams[side]: the side's team (24-byte header, its count at +7, then party rows of 88 bytes: moves at +2, PP at +24)
void Port_XcheckApplyMoves(uint8_t* const teams[2]) {
    int side;
    Init();
    for (side = 0; side < 2; side++) {
        uint8_t* team = teams[side];
        unsigned j, m, count;
        if (!g.haveMoves[side] || team == NULL) continue;
        count = team[7];
        for (j = 0; j < count && j < 12; j++) {
            uint8_t* row = team + 24 + j * 88;
            for (m = 0; m < 4; m++) {
                row[2 + m] = g.moves[side][m];
                row[24 + m] = g.moves[side][m] ? 5 : 0;
            }
        }
        if (g.out) fprintf(g.out, "M side=%d count=%u\n", side + 1, count), fflush(g.out);
    }
}

void Port_XcheckMoveStart(int side1) {
    Init();
    if (g.force) RestartEffects();
    Port_SyncEvent("move");
    if (side1) Port_SyncEvent("anim1");
    if (g.out) fprintf(g.out, "A side=%d\n", side1 ? 1 : 2), fflush(g.out);
}

// a fragment was mapped (Memmap_SetFragmentMap): a mini-game's own fragment (link 0x86000000-0x86BFFFFF, ids
// 0x50-0x5B) restarts the random numbers alike, as ares_ref's hook on Memmap_SetFragmentMap. The mini-games draw from
// the resident LCG and guRandom every frame from the Mini-Game Park on, so without this they reach the game with
// different states.
void Port_XcheckFragmentMapped(unsigned int id) {
    Init();
    if (id == 0x31) { // the battle engine (fragment79): replay ares's timing in the battle too (move animations)
        StartRetraces(id);
        return;
    }
    if (id < 0x50 || id > 0x5B) return;
    Port_SyncEvent("load"); // sync:load in a route: a mini-game's fragment was mapped (it starts loading)
    StartRetraces(id);
    if (!g.force) return;
    RestartEffects();
    if (g.out) fprintf(g.out, "G %u\n", id), fflush(g.out);
}

// The Mini-Game Park's select screen confirmed a game (func_87E07330): the cast of the mini-game (func_87F0EA40) rolls
// ~18 frames later from the resident LCG, whose state depends on how many select-screen effect draws ran before (the
// port loads faster than the console, so it runs ~200 more): restart the random numbers alike on both sides.
void Port_XcheckGameConfirm(void) {
    Init();
    if (!g.force) return;
    RestartEffects();
    if (g.out) fprintf(g.out, "C\n"), fflush(g.out);
}

// RecordSelection_PrepareTwoParties (fragment20): Battle Now! draws both random teams from guRandom, whose state
// depends on how many frames the main menu idled (func_82208A1C draws once a frame; the port reaches the menu ~8 frames
// sooner than the console): restart the random numbers alike on both sides, as ares_ref's hook on the same function.
void Port_XcheckPartyRoll(void) {
    Init();
    if (!g.force) return;
    RestartEffects();
    if (g.out) fprintf(g.out, "P\n"), fflush(g.out);
}

void Port_XcheckCommandStart(void) {
    Port_SyncEvent("cmd");
}
