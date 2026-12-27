/* port 13103: SURVIVAL (see ps2x_survival_13103.h). Plain C. */
#include "ps2x_survival_13103.h"
#include <stdatomic.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

static atomic_int g_active;
static atomic_llong g_startMs, g_doneMs, g_doneTime, g_bestMs;
static atomic_int g_kills0x10, g_killsNow, g_doneKills; /* kills at the start (x10, the stats are floats) */

static long long nowMs(void)
{
    struct timespec ts;
    timespec_get(&ts, TIME_UTC);
    return (long long)ts.tv_sec * 1000 + ts.tv_nsec / 1000000;
}

int ps2xSurv13103Available(void)
{
    static int s_on = -1;
    if (s_on < 0)
    {
        const char *e = getenv("PS2X_13103_OFF");
        s_on = (e != NULL && e[0] == '1') ? 0 : 1;
    }
    return s_on;
}

void ps2xSurv13103Begin(double killsNow)
{
    atomic_store(&g_kills0x10, (int)(killsNow * 10.0 + 0.5));
    atomic_store(&g_killsNow, 0);
    atomic_store(&g_startMs, nowMs());
    atomic_store(&g_doneMs, 0);
    atomic_store(&g_active, 1);
}

void ps2xSurv13103End(void) { atomic_store(&g_active, 0); }
int ps2xSurv13103Active(void) { return atomic_load(&g_active); }
double ps2xSurv13103Seconds(void) { return (double)(nowMs() - atomic_load(&g_startMs)) / 1000.0; }

int ps2xSurv13103Cap(void)
{
    const int extra = (int)(ps2xSurv13103Seconds() / 120.0);
    const int cap = SURV13103_GAME_CAP + (extra > 0 ? extra : 0);
    return cap < SURV13103_MAX_CAP ? cap : SURV13103_MAX_CAP;
}

static int killsSince(double killsNow)
{
    const int k = ((int)(killsNow * 10.0 + 0.5) - atomic_load(&g_kills0x10)) / 10;
    return k > 0 ? k : 0;
}

void ps2xSurv13103SeeKills(double killsNow) { atomic_store(&g_killsNow, killsSince(killsNow)); }

int ps2xSurv13103Over(double killsNow, const char *path, double *seconds, int *kills)
{
    const long long now = nowMs(), took = now - atomic_load(&g_startMs);
    const int k = killsSince(killsNow);
    double best = -1.0;
    int isBest = 0;
    FILE *f;
    atomic_store(&g_active, 0);
    atomic_store(&g_doneTime, took);
    atomic_store(&g_doneKills, k);
    atomic_store(&g_doneMs, now);
    if (seconds != NULL)
        *seconds = (double)took / 1000.0;
    if (kills != NULL)
        *kills = k;
    f = path != NULL ? fopen(path, "r") : NULL;
    if (f != NULL)
    {
        if (fscanf(f, "%lf", &best) != 1)
            best = -1.0;
        fclose(f);
    }
    if (best <= 0.0 || (double)took / 1000.0 > best)
    {
        isBest = 1;
        best = (double)took / 1000.0;
        f = path != NULL ? fopen(path, "w") : NULL;
        if (f != NULL)
        {
            fprintf(f, "%.1f\n%d\nsurvival best time in seconds, then its kills (port 13103)\n", best, k);
            fclose(f);
        }
    }
    atomic_store(&g_bestMs, (long long)(best * 1000.0));
    return isBest;
}

static void clockText(char *buf, int n, long long ms)
{
    const long long s = ms / 1000;
    if (s >= 3600)
        snprintf(buf, (size_t)n, "%lld:%02lld:%02lld", s / 3600, (s / 60) % 60, s % 60);
    else
        snprintf(buf, (size_t)n, "%lld:%02lld", s / 60, s % 60);
}

int ps2xSurv13103Banner(char *buf, int n)
{
    char t[24], b[24];
    if (buf == NULL || n <= 0)
        return 0;
    if (atomic_load(&g_active))
    {
        clockText(t, sizeof t, nowMs() - atomic_load(&g_startMs));
        snprintf(buf, (size_t)n, "SURVIVAL  %s  %d KILLS", t, atomic_load(&g_killsNow));
        return 1;
    }
    {
        const long long done = atomic_load(&g_doneMs);
        if (done == 0 || nowMs() - done > 20000)
            return 0;
        clockText(t, sizeof t, atomic_load(&g_doneTime));
        clockText(b, sizeof b, atomic_load(&g_bestMs));
        snprintf(buf, (size_t)n, "SURVIVAL OVER  %s  %d KILLS  (BEST %s)", t, atomic_load(&g_doneKills), b);
        return 1;
    }
}
