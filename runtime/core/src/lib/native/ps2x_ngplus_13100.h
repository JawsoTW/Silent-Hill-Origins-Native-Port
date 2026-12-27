/* port 13100 (12-24, the on-hold list's new unlockables: "New Game Plus (keep weapons, costumes and
   collectibles)"): PC SETTINGS > Extras > Modes > NEW GAME PLUS OFF (the default) / ON.
   The game already has a cleared-game new game: after the ending, ApplySettingsAndOpen_1D2840 writes the accolades,
   the unlockables and Special / Cleared = 1 into the save; loading that save starts a fresh game at IntroRoad and
   LinkNamedPairs_1CF748 hands over the unlocked extras (outfits, butcher knife, tesla rifle ...). Weapons and
   supplies are not kept.
   With NEW GAME PLUS ON they are: when the cleared save is written, the inventory's outfits, supplies, melee weapons
   and guns (lists Skn, Sup, Mel, Arm of *0x338B2C; each entry is 0x6C bytes, saved whole by the game itself) are
   copied to saves\ngplus.bin; when a cleared save is loaded, after the game's own extras, each copied item is given
   back (SpawnNamed_18DBA8, as the game gives its extras) and its saved values (ammo, uses) put back. Keys and notes
   stay behind, so the story plays as it should. An outfit or weapon the game already gave as an unlockable is not
   given twice. The copy is always made (also with the line OFF), so it can be turned on later.
   PS2X_13100_OFF=1: no copy, nothing given (the line shows OFF). Log lines "[extras] port 13100:". Plain C. */
#ifndef PS2X_NGPLUS_13100_H
#define PS2X_NGPLUS_13100_H
#include <stdint.h>
#ifdef __cplusplus
extern "C" {
#endif

#define NGP13100_MAX 192    /* entries kept at most */
#define NGP13100_ENTRY 0x6C /* bytes in one inventory entry (LoadEntries_18DF60) */

int ps2xNgp13100Available(void);
int ps2xNgp13100Enabled(void); /* the line (0 with PS2X_13100_OFF=1) */
void ps2xNgp13100SetEnabled(int on);
/* the inventory's lists in order (0x338AEC..): 0 Skn outfits, 1 Key, 2 Sup supplies, 3 Mel melee, 4 Arm guns, 5 Not
   notes. 1 for the lists New Game Plus keeps */
int ps2xNgp13100Keeps(int list);
/* 1 for the lists where one of a kind is enough (an item already there by name is not given again) */
int ps2xNgp13100OneOfAKind(int list);
/* the copy file: n entries of NGP13100_ENTRY bytes with their list number. 1 = written / read */
int ps2xNgp13100Write(const char *path, const uint8_t *entries, const uint8_t *lists, int n);
/* n read (0 .. max), or -1 when there is no file or it isn't one of ours */
int ps2xNgp13100Read(const char *path, uint8_t *entries, uint8_t *lists, int max);

#ifdef __cplusplus
}
#endif
#endif
