/* port 13101 (12-24, the on-hold list's new modes: "Nightmare difficulty"): PC SETTINGS > Extras >
   DIFFICULTY NORMAL (the default, the game's own) / NIGHTMARE.
   Every loss of health in the game goes through Burn_1268F8(character, f12 = amount) (TakeDamage_12AEB8 for
   monsters and bosses, Step_1375E0 for Travis). With NIGHTMARE the amount is scaled there: Travis (the character
   at *0x6F895C) takes 2x, every other character 0.5x (monsters and bosses need twice the hits). Healing (amount
   0 or less) is left alone. Works at once, also in a game already going; nothing is saved into the game's save.
   PS2X_13101_OFF=1: nothing scaled (the line shows NORMAL). Log lines "[extras] port 13101:". Plain C. */
#ifndef PS2X_NIGHTMARE_13101_H
#define PS2X_NIGHTMARE_13101_H
#ifdef __cplusplus
extern "C" {
#endif

enum
{
    kDiff13101Normal = 0,
    kDiff13101Nightmare = 1,
    kDiff13101Count = 2
};

int ps2xDiff13101Available(void);
int ps2xDiff13101Level(void); /* kDiff13101Normal with PS2X_13101_OFF=1 */
void ps2xDiff13101SetLevel(int level);
int ps2xDiff13101Parse(const char *text);     /* "normal" / "nightmare" (also 0 / 1); anything else = normal */
const char *ps2xDiff13101IniName(int level);  /* "normal" / "nightmare" */
const char *ps2xDiff13101MenuName(int level); /* "NORMAL" / "NIGHTMARE" */
/* the damage factor for the current level: isPlayer 1 = Travis */
float ps2xDiff13101Factor(int isPlayer);

#ifdef __cplusplus
}
#endif
#endif
