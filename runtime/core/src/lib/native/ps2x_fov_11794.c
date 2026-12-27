/* port 11794: FIELD OF VIEW (see ps2x_fov_11794.h). Plain C. */
#include "ps2x_fov_11794.h"

#include <stdio.h>
#include <stdlib.h>

static volatile int s_fov11794 = 0;

int ps2xFov11794Available(void)
{
    static int v = -1;
    if (v < 0)
    {
        const char *e = getenv("PS2X_11794_OFF");
        v = e && e[0] == '1' ? 0 : 1;
        fprintf(stderr, "[aspect] port 11794: FIELD OF VIEW %s\n",
                v ? "available (PC SETTINGS > Graphics; PS2X_11794_OFF=1: the game's view always)" : "never applied (PS2X_11794_OFF=1)");
    }
    return v;
}

static int clamp11794(int v) { return v < 0 || v >= kFov11794Count ? 0 : v; }
static const char *const kIni11794[kFov11794Count] = {"100", "105", "110", "115", "120", "125", "130"};
static const char *const kMenu11794[kFov11794Count] = {"GAME", "105%", "110%", "115%", "120%", "125%", "130%"};

int ps2xFov11794Level(void) { return s_fov11794; }
void ps2xFov11794SetLevel(int level)
{
    s_fov11794 = clamp11794(level);
}
int ps2xFov11794Parse(const char *t)
{
    int pct;
    if (!t)
        return 0;
    while (*t == ' ' || *t == '\t')
        ++t;
    pct = atoi(t);
    if (pct <= 100)
        return 0; /* (also "game") */
    if (pct >= 130)
        return kFov11794Count - 1;
    return (pct - 100 + 2) / 5;
}
const char *ps2xFov11794IniName(int level) { return kIni11794[clamp11794(level)]; }
const char *ps2xFov11794MenuName(int level) { return kMenu11794[clamp11794(level)]; }
float ps2xFov11794Scale(void)
{
    static int s_said = -1;
    const int level = ps2xFov11794Available() ? s_fov11794 : 0;
    if (level != s_said)
    {
        s_said = level;
        fprintf(stderr, "[aspect] port 11794: FIELD OF VIEW %s (the view x %.2f in gameplay; cutscenes and menus keep the game's)\n",
                kMenu11794[level], 1.0f + 0.05f * (float)level);
    }
    return 1.0f + 0.05f * (float)level;
}
