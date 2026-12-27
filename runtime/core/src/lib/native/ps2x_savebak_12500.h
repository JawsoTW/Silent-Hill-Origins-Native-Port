/* port 12500 (12-24, the PC features list: "save backups: keep the last few copies of each save"): SAVE BACKUPS
   in PC SETTINGS > Game > Saves: OFF (the default: nothing kept, as before), 3, 5 or 10. Before the game writes over a
   save (N.sav in the saves folder), the copy that is there is kept first in saves\backups\ as N_1.sav (the newest),
   the older ones moved down to N_2.sav ... N_<count>.sav; the oldest past the count is dropped then. One save writes
   its file a few times in a row: only the first write in 60 s keeps a copy, so one save = one backup.
   To use a backup: copy N_1.sav (or older) out of backups\ over N.sav while the game is closed.
   PS2X_12500_OFF=1: no backups whatever the setting says. Log lines "[saves] port 12500:". */
#ifndef PS2X_SAVEBAK_12500_H
#define PS2X_SAVEBAK_12500_H

#ifdef __cplusplus
extern "C" {
#endif

enum { kSaveBak12500Count = 4 };
int ps2xSaveBak12500Level(void); /* 0 OFF, 1 three, 2 five, 3 ten */
void ps2xSaveBak12500SetLevel(int level);
int ps2xSaveBak12500Parse(const char *text); /* "0" / "off", "3", "5", "10" (the nearest) */
const char *ps2xSaveBak12500IniName(int level);
const char *ps2xSaveBak12500MenuName(int level);
int ps2xSaveBak12500Available(void);
/* how many copies to keep now (0: none) */
int ps2xSaveBak12500Keep(void);

#ifdef __cplusplus
}
#endif

#endif
