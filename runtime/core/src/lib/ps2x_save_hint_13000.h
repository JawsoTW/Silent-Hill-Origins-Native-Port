/* port 13000: SAVE LIST BUTTON PLACES (12-12: "I want to be able to make an exact point at it, for both button
 * sets"). The hint under the save list has two button sets, Confirm and Edit. sho_pc.ini can put each one at an exact
 * place, in the game's 512 x 512 screen units (the log line "port 9005-9009: hint drawn at x,y" shows where the
 * hint is now):
 *   save_hint_confirm=x,y       the Confirm set (with a controller)
 *   save_hint_edit=x,y          the Edit set (with a controller)
 *   save_hint_confirm_keys=x,y  the Confirm set when the keyboard was used last (empty = save_hint_confirm)
 *   save_hint_edit_keys=x,y     the Edit set when the keyboard was used last (empty = save_hint_edit)
 * x is the set's left edge, y its top line. A set left empty stays at the game's place (both centred under the list).
 * The file is read again when it changes, so a place can be tuned while the game runs. PS2X_13000_OFF=1: as before.
 * Plain C. */
#ifndef PS2X_SAVE_HINT_13000_H
#define PS2X_SAVE_HINT_13000_H

#ifdef __cplusplus
extern "C" {
#endif

int sh13000On(void);                    /* PS2X_13000_OFF=1: 0 */
void sh13000Load(const char *iniPath);  /* reads the four places (again only when the file changed) */
/* which: 0 the Confirm set, 1 the Edit set; keyboard: the keyboard was used last. 1 = placed (*x, *y set) */
int sh13000Place(int which, int keyboard, float *x, float *y);

#ifdef __cplusplus
}
#endif

#endif
