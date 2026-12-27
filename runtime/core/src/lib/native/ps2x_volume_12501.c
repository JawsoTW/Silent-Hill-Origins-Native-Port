/* port 12501: MUSIC / EFFECTS / CUTSCENE VOLUME and MUTE IN BACKGROUND (see ps2x_volume_12501.h). Plain C. */
#include "ps2x_volume_12501.h"

#include <stdio.h>
#include <stdlib.h>

static volatile int s_level12501[kVol12501Kinds] = {100, 100, 100}; /* port 14402: in percent now, 0 .. 100 (the levels below are its tenths) */
static volatile int s_muteBg12501 = 0;
static volatile int s_focused12501 = 1;
static const char *const kIni12501[kVol12501Steps] = {"0", "10", "20", "30", "40", "50", "60", "70", "80", "90", "100"};
static const char *const kMenu12501[kVol12501Steps] = {"0%", "10%", "20%", "30%", "40%", "50%", "60%", "70%", "80%", "90%", "100%"};

int ps2xVol12501Available(void)
{
    static int v = -1;
    if (v < 0)
    {
        const char *e = getenv("PS2X_12501_OFF");
        v = e && e[0] == '1' ? 0 : 1;
        fprintf(stderr, "[audio] port 12501: MUSIC / EFFECTS / CUTSCENE VOLUME and MUTE IN BACKGROUND %s\n",
                v ? "available (PC SETTINGS > Sound; PS2X_12501_OFF=1: the game's levels always)" : "never applied (PS2X_12501_OFF=1)");
    }
    return v;
}

static int clampLevel12501(int v) { return v < 0 ? 0 : v > 10 ? 10 : v; }
static int clampKind12501(int k) { return k < 0 || k >= kVol12501Kinds ? 0 : k; }

int ps2xVol12501Level(int kind) { return (s_level12501[clampKind12501(kind)] + 5) / 10; } /* port 14402: the nearest tenth */
void ps2xVol12501SetLevel(int kind, int level) { s_level12501[clampKind12501(kind)] = clampLevel12501(level) * 10; }
/* port 14402 (12-25: "Sliders for the volume stuff 0-100"): the volumes in whole percent, 0 .. 100 */
int ps2xVol14402Fine(void)
{
    static int v = -1;
    if (v < 0)
    {
        const char *e = getenv("PS2X_14402_OFF"), *f = getenv("PS2X_14400_OFF");
        v = (e && e[0] == '1') || (f && f[0] == '1') ? 0 : 1;
        fprintf(stderr, "[audio] port 14402: MUSIC / EFFECTS / CUTSCENE VOLUME %s\n",
                v ? "0 .. 100% in steps of 1 (PS2X_14402_OFF=1: OFF / LOW / MEDIUM / HIGH)" : "in steps as before (PS2X_14402_OFF=1)");
    }
    return v;
}
int ps2xVol12501Pct(int kind) { return s_level12501[clampKind12501(kind)]; }
void ps2xVol12501SetPct(int kind, int pct) { s_level12501[clampKind12501(kind)] = pct < 0 ? 0 : pct > 100 ? 100 : pct; }
int ps2xVol12501ParsePct(const char *t)
{
    int pct;
    if (!t)
        return 100;
    while (*t == ' ' || *t == '\t')
        ++t;
    if (*t < '0' || *t > '9')
        return 100;
    pct = atoi(t);
    return pct < 0 ? 0 : pct > 100 ? 100 : pct;
}
const char *ps2xVol12501IniPct(int kind)
{
    static char s[kVol12501Kinds][8];
    const int k = clampKind12501(kind);
    if (!ps2xVol14402Fine())
        return kIni12501[clampLevel12501(ps2xVol12501Level(k))];
    snprintf(s[k], sizeof s[k], "%d", ps2xVol12501Pct(k));
    return s[k];
}
int ps2xVol12501Parse(const char *t)
{
    int pct;
    if (!t)
        return 10;
    while (*t == ' ' || *t == '\t')
        ++t;
    if (*t < '0' || *t > '9')
        return 10;
    pct = atoi(t);
    return clampLevel12501((pct + 5) / 10);
}
const char *ps2xVol12501IniName(int level) { return kIni12501[clampLevel12501(level)]; }
const char *ps2xVol12501MenuName(int level) { return kMenu12501[clampLevel12501(level)]; }
int ps2xVol12501MuteBg(void) { return s_muteBg12501; }
void ps2xVol12501SetMuteBg(int on) { s_muteBg12501 = on ? 1 : 0; }
void ps2xVol12501SetFocused(int focused)
{
    static int s_said = -1;
    s_focused12501 = focused ? 1 : 0;
    if (s_muteBg12501 && s_said != s_focused12501 && ps2xVol12501Available())
    {
        s_said = s_focused12501;
        fprintf(stderr, "[audio] port 12501: MUTE IN BACKGROUND: %s\n", s_focused12501 ? "the window is in use: sound on" : "the window isn't in use: muted");
    }
}
int ps2xVol12501Gain(int kind)
{
    /* (a level's loudness: the square of its fraction, so the steps sound even; 50% = a quarter of the level = -12 dB.
       port 14402: worked out for any percent; the same numbers as the old table at 0, 10 .. 100) */
    int pct;
    if (!ps2xVol12501Available())
        return 0x8000;
    if (s_muteBg12501 && !s_focused12501)
        return 0;
    pct = s_level12501[clampKind12501(kind)];
    return (pct * pct * 32768 + 5000) / 10000;
}
