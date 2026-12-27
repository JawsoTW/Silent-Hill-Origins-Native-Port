/* port 13116 (12-24, the on-hold list's new unlockables: "Model Viewer"): PC SETTINGS > Extras > Gallery >
   MODEL VIEWER. Left / right (while the line is picked) go through the game's item models (weapons, ammo, healing,
   equipment, key items: 97 of the 164 CInventoryItemDef files; notes and outfits are left out); cross opens the
   game's own examine screen with that item, as the inventory's EXAMINE does, and circle there comes back to
   PC SETTINGS. The names here are only the line's words; the game loads the item by its file name. Plain C.
   PS2X_13116_OFF=1: the line shows OFF and does nothing. */
#ifndef PS2X_MODEL_13116_H
#define PS2X_MODEL_13116_H
#ifdef __cplusplus
extern "C" {
#endif

int ps2xModel13116On(void);
int ps2xModel13116Count(void);
const char *ps2xModel13116File(int i);  /* "healthdrink" (CInventoryItemDef.<file>) */
const char *ps2xModel13116Label(int i); /* "HEALTH DRINK" */
int ps2xModel13116Pick(void);           /* the item showing on the line */
void ps2xModel13116Step(int dir);       /* -1 / +1, wraps */

#ifdef __cplusplus
}
#endif
#endif
