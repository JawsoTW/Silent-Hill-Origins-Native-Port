/* port 13103 (12-24, the on-hold list's new modes: "Survival"): PC SETTINGS > Extras > GAME MODE SURVIVAL.
   New Game starts on the streets after the sanitarium (TO_SA, the zone with the most monster spawners: 19) with
   Boss Rush's kit (every gun, ammo, health items). The game's spawners keep sending monsters as Travis walks the
   streets, as they always do; Survival lets more of them out at once as time goes on: the game allows 3 monsters
   at a time (CheckNearby_14B1E8: GetGlobal_1A47B0()->+8 below 3), Survival 1 more every 2 minutes, up to 8. The run
   lasts until Travis dies (Burn_1268F8 leaves his health +0xBDC at 0 or below); the time and the kills (the game's
   own melee, gun and fist kill counts, stats 0..2 at 0x6BF9A0) show in the bottom right corner, the best time is
   kept in saves\survival_best.txt. A save loaded or another New Game ends the run.
   PS2X_13103_OFF=1: no SURVIVAL choice. Log lines "[extras] port 13103:". Plain C. */
#ifndef PS2X_SURVIVAL_13103_H
#define PS2X_SURVIVAL_13103_H
#ifdef __cplusplus
extern "C" {
#endif

#define SURV13103_GAME_CAP 3 /* the game's own monsters at a time */
#define SURV13103_MAX_CAP 8

int ps2xSurv13103Available(void);
void ps2xSurv13103Begin(double killsNow);
void ps2xSurv13103End(void);
int ps2xSurv13103Active(void);
double ps2xSurv13103Seconds(void);
/* monsters at a time allowed now (SURV13103_GAME_CAP .. SURV13103_MAX_CAP) */
int ps2xSurv13103Cap(void);
/* the kills counter seen now (the stats' sum), for the corner */
void ps2xSurv13103SeeKills(double killsNow);
/* Travis died: the run ends, its time and kills kept for the corner; 1 = a new best time (written to path) */
int ps2xSurv13103Over(double killsNow, const char *path, double *seconds, int *kills);
int ps2xSurv13103Banner(char *buf, int n);

#ifdef __cplusplus
}
#endif
#endif
