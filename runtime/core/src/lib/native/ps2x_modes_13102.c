/* port 13102: GAME MODE / BOSS RUSH (see ps2x_modes_13102.h). Plain C. */
#include "ps2x_modes_13102.h"
#include "ps2x_survival_13103.h" /* port 13103 */
#include "ps2x_sysunlock_13105.h" /* port 13119: ps2xSysBeaten13112 */
#include <stdatomic.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <ctype.h> /* port 13107 */

static atomic_int g_mode;
static atomic_int g_active, g_stage, g_inBoss;
static atomic_llong g_startMs, g_doneMs, g_doneTime; /* done: when the last fight was left, and the run's time (ms) */
static atomic_llong g_bestMs;                        /* the best kept when the run was done, -1 none */

static const char *const kAreas[] = {"hospital_boss", "sanitarium_boss", "theater_boss", "motel_butcher", "motel_boss", "final_boss"};
static const char *const kNames[] = {"HOSPITAL", "SANITARIUM", "THEATER", "THE BUTCHER", "MOTEL", "THE LAST FIGHT"};
#define RUSH_COUNT ((int)(sizeof(kAreas) / sizeof(kAreas[0])))

static long long nowMs(void)
{
    struct timespec ts;
    timespec_get(&ts, TIME_UTC);
    return (long long)ts.tv_sec * 1000 + ts.tv_nsec / 1000000;
}

int ps2xMode13102Available(void)
{
    static int s_on = -1;
    if (s_on < 0)
    {
        const char *e = getenv("PS2X_13102_OFF");
        s_on = (e != NULL && e[0] == '1') ? 0 : 1;
    }
    return s_on;
}

/* port 13119: NORMAL until the system save says the game was finished once (PS2X_13119_OFF=1: as before) */
static int locked13119(void)
{
    static int on = -1;
    if (on < 0)
    {
        const char *e = getenv("PS2X_13119_OFF");
        on = !(e && e[0] == '1');
    }
    return on && ps2xSysBeaten13112() == 0;
}
int ps2xMode13102(void) { return ps2xMode13102Available() && !locked13119() ? atomic_load(&g_mode) : kMode13102Normal; }

void ps2xMode13102Set(int mode)
{
    if (mode < 0 || mode >= kMode13102Count)
        mode = kMode13102Normal;
    if (mode == kMode13102Survival && !ps2xSurv13103Available()) /* port 13103: PS2X_13103_OFF=1 */
        mode = kMode13102Normal;
    atomic_store(&g_mode, mode);
}

int ps2xMode13102Parse(const char *text)
{
    if (text != NULL && (strcmp(text, "boss_rush") == 0 || strcmp(text, "1") == 0))
        return kMode13102BossRush;
    if (text != NULL && strcmp(text, "survival") == 0) /* port 13103 */
        return kMode13102Survival;
    return kMode13102Normal;
}

const char *ps2xMode13102IniName(int mode)
{
    return mode == kMode13102BossRush ? "boss_rush" : mode == kMode13102Survival ? "survival" : "normal";
}
const char *ps2xMode13102MenuName(int mode)
{
    return mode == kMode13102BossRush ? "BOSS RUSH" : mode == kMode13102Survival ? "SURVIVAL" : "NORMAL";
}

int ps2xRush13102Count(void) { return RUSH_COUNT; }
const char *ps2xRush13102Area(int stage) { return stage >= 0 && stage < RUSH_COUNT ? kAreas[stage] : NULL; }
const char *ps2xRush13102Name(int stage) { return stage >= 0 && stage < RUSH_COUNT ? kNames[stage] : ""; }

void ps2xRush13102Begin(void)
{
    atomic_store(&g_stage, 0);
    atomic_store(&g_inBoss, 1);
    atomic_store(&g_startMs, nowMs());
    atomic_store(&g_doneMs, 0);
    atomic_store(&g_active, 1);
}

void ps2xRush13102End(void)
{
    atomic_store(&g_active, 0);
    atomic_store(&g_inBoss, 0);
}

int ps2xRush13102Active(void) { return atomic_load(&g_active); }
int ps2xRush13102Stage(void) { return atomic_load(&g_stage); }
int ps2xRush13102InBoss(void) { return atomic_load(&g_inBoss); }
void ps2xRush13102SetInBoss(int in) { atomic_store(&g_inBoss, in ? 1 : 0); }

double ps2xRush13102Seconds(void) { return (double)(nowMs() - atomic_load(&g_startMs)) / 1000.0; }

int ps2xRush13102Advance(double *seconds)
{
    const int next = atomic_load(&g_stage) + 1;
    if (next < RUSH_COUNT)
    {
        atomic_store(&g_stage, next);
        atomic_store(&g_inBoss, 1);
        return next;
    }
    const long long now = nowMs(), took = now - atomic_load(&g_startMs);
    atomic_store(&g_doneTime, took);
    atomic_store(&g_doneMs, now);
    ps2xRush13102End();
    if (seconds != NULL)
        *seconds = (double)took / 1000.0;
    return -1;
}

double ps2xRush13102ReadBest(const char *path)
{
    FILE *f = path != NULL ? fopen(path, "r") : NULL;
    double s = -1.0;
    if (f == NULL)
        return -1.0;
    if (fscanf(f, "%lf", &s) != 1 || s <= 0.0)
        s = -1.0;
    fclose(f);
    return s;
}

int ps2xRush13102KeepBest(const char *path, double seconds)
{
    const double best = ps2xRush13102ReadBest(path);
    FILE *f;
    if (best > 0.0 && best <= seconds)
    {
        atomic_store(&g_bestMs, (long long)(best * 1000.0));
        return 0;
    }
    atomic_store(&g_bestMs, (long long)(seconds * 1000.0));
    f = path != NULL ? fopen(path, "w") : NULL;
    if (f == NULL)
        return 1;
    fprintf(f, "%.1f\nboss rush best time in seconds (port 13102)\n", seconds);
    fclose(f);
    return 1;
}

static void clockText(char *buf, int n, long long ms)
{
    const long long s = ms / 1000;
    if (s >= 3600)
        snprintf(buf, (size_t)n, "%lld:%02lld:%02lld", s / 3600, (s / 60) % 60, s % 60);
    else
        snprintf(buf, (size_t)n, "%lld:%02lld", s / 60, s % 60);
}

int ps2xRush13102Banner(char *buf, int n)
{
    char t[24], b[24];
    if (buf == NULL || n <= 0)
        return 0;
    if (atomic_load(&g_active))
    {
        const int stage = atomic_load(&g_stage);
        clockText(t, sizeof t, nowMs() - atomic_load(&g_startMs));
        snprintf(buf, (size_t)n, "BOSS RUSH  %d/%d %s  %s", stage + 1, RUSH_COUNT, ps2xRush13102Name(stage), t);
        return 1;
    }
    {
        const long long done = atomic_load(&g_doneMs);
        if (done == 0 || nowMs() - done > 20000)
            return 0;
        clockText(t, sizeof t, atomic_load(&g_doneTime));
        clockText(b, sizeof b, atomic_load(&g_bestMs));
        snprintf(buf, (size_t)n, "BOSS RUSH DONE  %s  (BEST %s)", t, b);
        return 1;
    }
}

/* port 13107 (12-25: "the butcher in boss rush doesn't spawn, I think it's because we came in through the wrong
   door"; "the timer doesn't stop when you go back to the main menu"). The kitchen's (MO_1_Kitchen) butcher spawner
   (CEnemyBehaviour.Butcher, MO_1_K_E_Butcher1) is tied to the door from MO_1_SingleBays, as every boss spawner is tied
   to its story door (the hospital's to HO_1_ExamRoom_D, the motel's to MO_1_Room500Stairs_D); the story reaches the
   kitchen that way (the single bays' testKitchen relay). Run 308's log: "on to 4/6 THE BUTCHER (zone MO_1_Kitchen,
   entrance MO_1_Diner ...)" and no butcher. And quitting to the main menu went through nothing that ended a run. */
int ps2xRush13107On(void)
{
    static int on = -1;
    if (on < 0)
    {
        const char *e = getenv("PS2X_13107_OFF");
        on = (e && *e == '1') ? 0 : 1;
    }
    return on;
}
const char *ps2xRush13107Entrance(const char *id, const char *entrance)
{
    if (ps2xRush13107On() && id != NULL && strcmp(id, "motel_butcher") == 0)
        return "MO_1_SingleBays";
    return entrance;
}
int ps2xRush13107MenuMovie(const char *name)
{
    char up[160];
    size_t i = 0;
    if (name == NULL)
        return 0;
    for (; name[i] != 0 && i + 1 < sizeof up; ++i)
        up[i] = (char)toupper((unsigned char)name[i]);
    up[i] = 0;
    {
        const char *mv = strstr(up, "MOVIES");
        return mv != NULL && strstr(mv, "MENU") != NULL;
    }
}

/* port 13113: the New Game DIFFICULTY step (see ps2x_modes_13102.h) */
static atomic_int g_diffPick13113 = -1;
int ps2xDiff13113On(void)
{
    static int on = -1;
    if (on < 0)
    {
        const char *e = getenv("PS2X_13113_OFF");
        on = (e && *e == '1') ? 0 : 1;
    }
    return on;
}
int ps2xDiff13113Pick(void) { return ps2xDiff13113On() ? atomic_load(&g_diffPick13113) : -1; }
void ps2xDiff13113SetPick(int level) { atomic_store(&g_diffPick13113, level < -1 ? -1 : level > 11 ? 11 : level); }
