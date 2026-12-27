/* port 13105 (12-24: "Ng+ already exists technically", "Drop it but keep unlockables as a separate system save
   file", "We also need to ability to start without the unlockables as well"): replaces 13100's NEW GAME PLUS carry-over.
   The game keeps its 14 accolades ("Acc", table 0x3388B8) and 22 unlockables ("Unl", table 0x3388F0: butcher knife,
   motel room key, night vision, tesla rifle, two blood options, 14 outfits, fire axe, gauntlets) only in its game data,
   so they live in the save slots, and the cleared save hands them over only when that one save is loaded.
   With 13105 they are also kept in ONE system save, saves\system.sav, beside the slots: every accolade or unlockable the
   game sets (ApplyTableEntry3388B8 / 3388F0) and all of them when the cleared save is written (ApplySettingsAndOpen_1D2840)
   go into it, with the times the game was finished (stat 9). PC SETTINGS > Extras > UNLOCKABLES (13100's line, now ON
   by default):
     ON   every New Game (Startup4_1D1018's first zone, 0x1CF978) and every cleared-save start (LinkNamedPairs_1CF748)
          gets everything earned so far, from any save, handed over as the game does it (SpawnNamed_18DBA8).
     OFF  a New Game and a cleared-save start get none of it (the earned ones stay in system.sav for later).
   The cleared save itself and the game's other saves are written as before. 13100's saves\ngplus.bin is no longer
   made or read.
   PS2X_13105_OFF=1: no system save, the game's own cleared-save extras as before. Log lines "[extras] port 13105:".
   Plain C. */
#ifndef PS2X_SYSUNLOCK_13105_H
#define PS2X_SYSUNLOCK_13105_H
#ifdef __cplusplus
extern "C" {
#endif

#define SYS13105_ACC 14
#define SYS13105_UNL 22

typedef struct Ps2xSys13105
{
    int acc[SYS13105_ACC];
    int unl[SYS13105_UNL];
    int cleared; /* times the game was finished */
    int extreme; /* port 13113: the EXTREME difficulties unlocked, 0 .. 10 (line "extreme N") */
} Ps2xSys13105;

int ps2xSys13105Available(void);
/* 1 = read (a missing file reads as all 0 and returns 0) */
int ps2xSys13105Load(const char *path, Ps2xSys13105 *s);
int ps2xSys13105Save(const char *path, const Ps2xSys13105 *s);
/* table 0 = accolades, 1 = unlockables: keeps the higher value; 1 = it changed */
int ps2xSys13105Note(Ps2xSys13105 *s, int table, int index, int value);
int ps2xSys13105Count(const Ps2xSys13105 *s, int table); /* how many are set */
/* port 13112: 1 = the system save says the game has been finished at least once (its "cleared" count). The one
   "beaten" test for the extras (the butcher ending with UNLOCKABLES ON, rain colour) */
int ps2xSysBeaten13112(void);

#ifdef __cplusplus
}
#endif
#endif
