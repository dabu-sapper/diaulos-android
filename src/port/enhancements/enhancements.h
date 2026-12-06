// The port's enhancements from hippodrome-utils (the team's shared library, the hippodrome-utils submodule; specs in
// hippodrome-utils/docs/specs), as Stadion has them (stadion src/port/enhancements). Each is a setting (port CVar
// gEnhancements.<Name>, on by default: Diaulos is an enhancement port) with a PORT_<NAME>=0/1 override for tests.
//
// enhancements.cpp keeps the settings and the side files; the game-side parts (battle_cards.c and the others in this
// folder) are compiled with the game code, since they read its structs, and the game calls them through the hooks in
// DiaulosPort.h ("Enhancements").
#ifndef DIAULOS_ENHANCEMENTS_H
#define DIAULOS_ENHANCEMENTS_H

#include <stdint.h>

#include <hippodrome/summary_card.h>
#include <hippodrome/trainer_memory.h>

#ifdef __cplusplus
extern "C" {
#endif

// PORT_ENH_LOG=1: what the enhancements do, on stderr (tests).
int Port_Enh_Log(void);

// Side summary bars and speed estimates (PARTY_SUMMARY_BARS, SPEED_STAT_ESTIMATE): gEnhancements.SummaryBars;
// PORT_SUMMARY_BARS=0/1 overrides it.
int Port_Enh_SummaryBarsEnabled(void);
void Port_Enh_SetSummaryBarsEnabled(int on);

// Trainer memory (TRAINER_MEMORY): gEnhancements.TrainerMemory (PORT_TRAINER_MEMORY=0/1 overrides it). The memory is
// <save>.memory beside the save (read on first use), written when it changed. Battles keep it up to date even while
// the setting is off; the setting decides whether the screen and the cards use it.
int Port_Enh_TrainerMemoryEnabled(void);
void Port_Enh_SetTrainerMemoryEnabled(int on);
hu_tm* Port_Enh_Memory(void);
void Port_Enh_SaveMemory(void);
const char* Port_Enh_MemoryPath(void);

// The save's path (os_devices.cpp), which the side files are named after.
const char* Port_FlashFilePath(void);

#ifdef __cplusplus
}
#endif

#endif
