// Battle cross-check hooks against the original game in ares (tools/ares_ref/ares_ref.cpp, namespace xcheck: the same
// rules at the same places). All off unless their PORT_* switch is set.
//
// PORT_XCHECK_RNG=<seed>: the battle's random numbers seeded alike on both sides. The battle's only entropy is the
//   osGetCount() that Battle_InitState stores as the seed of its random byte buffer; with a seed that call gets a
//   splitmix64 value instead. The COM's pre-battle choices reseed the resident LCG from osGetCount() too (its team
//   pick, fragment81 func_84302148; its order and lead, fragment80 func_842033EC with guRandom): those calls get
//   splitmix64 values as well, and guRandom restarts first. The presentation draws from guRandom (particles) and from the resident LCG
//   func_8003570C (D_80124D50: camera presets); both restart at each battle's start and at each move's presentation.
// PORT_XCHECK=<file>: the seeds drawn ("R <function> <call> 0 <value>"), battle starts ("B") and move presentations
//   ("A side=<n>"), as ares_ref's ARES_REF_XCHECK (frame numbers differ: the port's are route frames).
// PORT_XCHECK_MOVES1 / PORT_XCHECK_MOVES2=<m1>,<m2>,<m3>,<m4>: every Pokémon of side 1 (1P) / 2 gets these moves (move
//   ids, 0 = none; PP 5 each) when the battle starts (tools/move_anim: the move under test on 1P, Splash on the COM).
// PORT_XCHECK_HIT=1: every move hits: the accuracy roll of the hit check (func_84125080 in func_841284A4) counts as 0,
//   the lowest roll (it is still drawn, so the random numbers after it stay the same). Moves that fail for another
//   reason (Dream Eater on an awake target, a one-hit KO against a higher level) still fail.
// Sync events (PORT_SYNC, os_devices.cpp): "cmd" when the engine asks for 1P's action (the command menu comes up),
// "move" when a move's presentation starts ("<user> used <move>!", func_841125F4 set 2; the animation follows),
// "anim1" when its user is 1P's.
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "DiaulosPort.h"

extern uint8_t *D_84195200[2];
extern uint8_t *D_84195208[2];
extern uint8_t *D_84193DD0;
extern uint8_t D_841951BC;
extern unsigned int D_80124D50; // func_8003570C's state (game/src/36300.c)

static struct {
    int init, force, hit, camera;
    uint32_t seed;
    FILE* out;
    uint32_t calls[4];
    uint8_t moves[2][4];
    int haveMoves[2];
    int hpPercent[2], status[2];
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
    g.camera = (v = getenv("PORT_XCHECK_CAMERA")) != NULL && *v && *v != '0';
    for (int side = 0; side < 2; side++) {
        char key[32];
        snprintf(key, sizeof(key), "PORT_XCHECK_HP%d", side + 1);
        v = getenv(key); g.hpPercent[side] = v ? atoi(v) : -1;
        snprintf(key, sizeof(key), "PORT_XCHECK_STATUS%d", side + 1);
        v = getenv(key); g.status[side] = v ? atoi(v) : -1;
    }
    ParseMoves(getenv("PORT_XCHECK_MOVES1"), g.moves[0], &g.haveMoves[0]);
    ParseMoves(getenv("PORT_XCHECK_MOVES2"), g.moves[1], &g.haveMoves[1]);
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
    if (!g.force || fn < 0 || fn >= 4) return count;
    if (fn >= 1) RestartEffects(); // the COM's pre-battle reseeds also draw guRandom (func_842033EC): restart it alike
    v = StreamValue(g.seed, (uint32_t)fn << 16, g.calls[fn]);
    if (g.out) fprintf(g.out, "R %s %u 0 %u\n", name, g.calls[fn], v), fflush(g.out);
    g.calls[fn]++;
    return v;
}

// teams[side]: the side's team (24-byte header, its count at +7, then party rows of 88 bytes: moves at +2, PP at +24)
void Port_XcheckApplyMoves(uint8_t* const teams[2]) {
    int side;
    Init();
    for (side = 0; side < 2; side++) {
        uint8_t* team = teams[side];
        unsigned j, m, count;
        if (team == NULL || (!g.haveMoves[side] && g.hpPercent[side] < 0 && g.status[side] < 0)) continue;
        count = team[7];
        for (j = 0; j < count && j < 12; j++) {
            uint8_t* row = team + 24 + j * 88;
            for (m = 0; g.haveMoves[side] && m < 4; m++) {
                row[2 + m] = g.moves[side][m];
                row[24 + m] = g.moves[side][m] ? 5 : 0;
            }
            if (g.hpPercent[side] >= 1 && g.hpPercent[side] <= 100) {
                uint16_t maximum, hp;
                memcpy(&maximum, row + 0x28, 2);
                hp = maximum * g.hpPercent[side] / 100;
                if (maximum && !hp) hp = 1;
                memcpy(row + 0x26, &hp, 2);
            }
            if (g.status[side] >= 0 && g.status[side] <= 255) row[0x24] = g.status[side];
        }
        if (g.out) fprintf(g.out, "M side=%d count=%u\n", side + 1, count), fflush(g.out);
    }
}

// Stable battle fields at identical semantic boundaries on both implementations.
// Party rows contain native halfwords on the port; ares reads CPU-order halfwords.
static void State(const char *event, unsigned side, unsigned move) {
    extern uint64_t Port_RouteTick(void);
    unsigned i, slot;
    if (!g.out) return;
    fprintf(g.out, "S event=%s side=%u move=%u frame=%llu", event, side, move,
            (unsigned long long)Port_RouteTick());
    for (i = 0; i < 2; i++) {
        const uint8_t *row = D_84195200[i];
        uint16_t hp = 0, maximum = 0;
        if (row == NULL) { fprintf(g.out, " p%u=none", i + 1); continue; }
        memcpy(&hp, row + 0x26, 2);
        memcpy(&maximum, row + 0x28, 2);
        fprintf(g.out, " p%u=%u,%u,%u,%u", i + 1, row[0], hp, maximum, row[0x24]);
        for (slot = 0; slot < 4; slot++) fprintf(g.out, ",%u", row[2 + slot]);
        for (slot = 0; slot < 4; slot++) fprintf(g.out, ",%u", row[24 + slot]);
    }
    fputc('\n', g.out);
    fprintf(g.out, "Q event=%s side=%u move=%u", event, side, move);
    for (i = 0; i < 2; i++) {
        const uint8_t *row = D_84195208[i];
        uint16_t half;
        if (!row) { fprintf(g.out, " b%u=none", i + 1); continue; }
        fprintf(g.out, " b%u=%u,%u,%u", i + 1, row[0], row[1], row[2]);
        for (slot = 5; slot < 13; slot++) fprintf(g.out, ",%u", row[slot]);
        for (slot = 0x1E; slot < 0x25; slot++) fprintf(g.out, ",%u", row[slot]);
        memcpy(&half, row + 0x2C, 2); fprintf(g.out, ",%u", half);
        for (slot = 0x32; slot < 0x46; slot += 2) {
            memcpy(&half, row + slot, 2); fprintf(g.out, ",%u", half);
        }
        fprintf(g.out, " flags%u=", i + 1);
        for (slot = 0xD; slot <= 0x11; slot++) fprintf(g.out, "%s%u", slot == 0xD ? "" : ",", row[slot]);
    }
    fputc('\n', g.out);
    fflush(g.out);
}

void Port_XcheckMoveCommand(unsigned int move) {
    Init();
    if (!move) return;
    if (D_841951BC == 0) Port_SyncEvent("exec1");
    if (!g.out) return;
    fprintf(g.out, "E side=%u move=%u\n", D_841951BC + 1, move);
    State("execute", D_841951BC + 1, move);
}

void Port_XcheckAnimationRecord(int side1, int index) {
    Init();
    if (side1 && index >= 0 && index < 251) Port_SyncEvent("record1");
    if (g.out && index >= 0 && index < 251) {
        fprintf(g.out, "V side=%u move=%d\n", side1 ? 1 : 2, index + 1);
        fflush(g.out);
    }
}

void Port_XcheckCamera(unsigned int side, const float* fovy, const float* eye, const float* at) {
    extern uint64_t Port_RouteTick(void);
    uint32_t bits[14];
    Init();
    if (!g.camera || !g.out) return;
    // Camera projection scalars are consecutive, as are at and up.
    memcpy(bits, fovy, 20);
    memcpy(bits + 5, eye, 12);
    memcpy(bits + 8, at, 24);
    fprintf(g.out, "C side=%u frame=%llu", side, (unsigned long long)Port_RouteTick());
    for (unsigned i = 0; i < 14; i++) fprintf(g.out, " %08x", bits[i]);
    fputc('\n', g.out);
    fflush(g.out);
}

void Port_XcheckMatrices(const uint32_t* projection, const uint32_t* view) {
    extern uint64_t Port_RouteTick(void);
    Init();
    if (!g.camera || !g.out) return;
    fprintf(g.out, "T frame=%llu", (unsigned long long)Port_RouteTick());
    for (unsigned i = 0; i < 32; i++) fprintf(g.out, " %08x", i < 16 ? projection[i] : view[i - 16]);
    fputc('\n', g.out);
    fflush(g.out);
}

void Port_XcheckMoveStart(int side1) {
    Init();
    {
        extern uint16_t D_80094904;
        const char* clock = getenv("PORT_XCHECK_EFFECT_CLOCK");
        if (g.out) fprintf(g.out, "K effect_clock=%u reset=%s\n", D_80094904, g.force && clock ? clock : "none");
        if (g.force && clock) D_80094904 = (uint16_t)strtoul(clock, NULL, 0);
    }
    if (g.force) RestartEffects();
    Port_SyncEvent("move");
    if (side1) Port_SyncEvent("anim1");
    if (g.out) fprintf(g.out, "A side=%d move=%u\n", side1 ? 1 : 2, D_84193DD0 ? D_84193DD0[8] : 0), fflush(g.out);
    State("present", side1 ? 1 : 2, D_84193DD0 ? D_84193DD0[8] : 0);
}

void Port_XcheckCommandStart(void) {
    Init();
    State("cmd", 1, 0);
    Port_SyncEvent("cmd");
}
