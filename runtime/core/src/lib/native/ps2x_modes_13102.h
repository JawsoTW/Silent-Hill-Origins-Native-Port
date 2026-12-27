/* port 13102 (12-24, the on-hold list's new modes: "Boss Rush (Level Select boss jumps kept for it)"):
   PC SETTINGS > Extras > GAME MODE NORMAL (the default, the game's own story) / BOSS RUSH.
   BOSS RUSH: New Game starts at the hospital boss (Level Select's own boss jump, which it wins over), with every
   gun, its ammo and health items. The six fights come one after another, in the story's order: hospital,
   sanitarium, theater, the butcher at the motel, the motel, the last fight. When Travis leaves a boss room alive,
   after its fight, the room he is sent to (Setup_179FF8's zone and entrance) becomes the next boss's, with that
   boss's story switches (Level Select's packs). Walking back out through the door he came in is not a win: the
   run waits until he goes into the boss room again. The run ends when the last fight is left (the game then goes
   on to its ending), when Travis dies, when a save is loaded or when a normal New Game starts. The time (real
   time from New Game, pauses included) shows in the bottom right corner; the best time is kept in
   saves\bossrush_best.txt.
   PS2X_13102_OFF=1: GAME MODE is always NORMAL. Log lines "[extras] port 13102:". Plain C. */
#ifndef PS2X_MODES_13102_H
#define PS2X_MODES_13102_H
#ifdef __cplusplus
extern "C" {
#endif

enum
{
    kMode13102Normal = 0,
    kMode13102BossRush = 1,
    kMode13102Survival = 2, /* port 13103 (ps2x_survival_13103.h) */
    kMode13102Count = 3
};

int ps2xMode13102Available(void);
int ps2xMode13102(void); /* kMode13102Normal with PS2X_13102_OFF=1 */
void ps2xMode13102Set(int mode);
int ps2xMode13102Parse(const char *text);     /* "normal" / "boss_rush" / "survival" (13103); anything else = normal */
const char *ps2xMode13102IniName(int mode);
const char *ps2xMode13102MenuName(int mode);

/* the boss rush: its fights in order, by Level Select id ("hospital_boss" ...) and a short name for the corner */
int ps2xRush13102Count(void);
const char *ps2xRush13102Area(int stage);
const char *ps2xRush13102Name(int stage);
void ps2xRush13102Begin(void);          /* a new run at stage 0, in the boss room, the clock started */
void ps2xRush13102End(void);            /* the run given up (nothing kept) */
int ps2xRush13102Active(void);
int ps2xRush13102Stage(void);
int ps2xRush13102InBoss(void);          /* 1 while Travis is in the current boss's room */
void ps2xRush13102SetInBoss(int in);
/* the current boss is beaten: the next stage, or -1 when that was the last one (the run is then done, its time
   kept for the corner and in *seconds) */
int ps2xRush13102Advance(double *seconds);
double ps2xRush13102Seconds(void);      /* since Begin */
/* the best time in the file (seconds), or -1 when there is none; Keep writes a new best: 1 = it was one */
double ps2xRush13102ReadBest(const char *path);
int ps2xRush13102KeepBest(const char *path, double seconds);
/* the corner's text: 1 = something to show (a run going, or 20 s after one was finished) */
int ps2xRush13102Banner(char *buf, int n);

/* port 13107: the door each boss room is entered by in BOSS RUSH and LEVEL SELECT: the butcher's kitchen from the
   single bays (the butcher's spawner only sends him to a Travis coming that way), any other area as it was.
   PS2X_13107_OFF=1: as before (the diner door) */
const char *ps2xRush13107Entrance(const char *id, const char *entrance);
/* port 13107: 1 = the game is starting the main menu's movie (a name with MOVIES and MENU in it): a run going ends */
int ps2xRush13107MenuMovie(const char *name);
int ps2xRush13107On(void);
/* port 13113: the New Game DIFFICULTY step (12-25): 0 NORMAL, 1 HARD, 1 + k EXTREME k (k = 1 .. 10, each one
   unlocked by finishing a game on the one before; for now each plays as HARD). The pick is the level chosen for the
   next New Game, -1 = none (a start that skipped the step: 13101's level). PS2X_13113_OFF=1: no step */
int ps2xDiff13113On(void);
int ps2xDiff13113Pick(void);
void ps2xDiff13113SetPick(int level);
int ps2xSysExtreme13113(void); /* in the extras glue: the EXTREMEs unlocked (system save), 0 .. 10 */
int ps2xDiff13113Now(void);    /* in the extras glue: the level of the game being played (its save), -1 = not known */

#ifdef __cplusplus
}
#endif
#endif
