/* ports 12304 / 12305: GROUND FOG, LIGHTS IN FOG (see ps2x_fog_12304.h; drawn in ps2x_volfog_11790.c). Plain C. */
#include "ps2x_fog_12304.h"

#include <stdio.h>
#include <stdlib.h>

static volatile int s_ground12304 = 0, s_lights12305 = 0;

static int env12304(const char *name, const char *what)
{
#if defined(__vita__) || defined(__3DS__) || defined(_3DS)
    (void)name;
    (void)what;
    return 0;
#else
    const char *e = getenv(name);
    const int v = e && e[0] == '1' ? 0 : 1;
    fprintf(stderr, "[librw] %s %s\n", what, v ? "available (PC SETTINGS > Effects)" : "never drawn (its _OFF switch)");
    return v;
#endif
}

int ps2xGroundFog12304Available(void)
{
    static int v = -1;
    if (v < 0)
        v = env12304("PS2X_12304_OFF", "port 12304: GROUND FOG");
    return v;
}
int ps2xGroundFog12304Level(void) { return s_ground12304; }
void ps2xGroundFog12304SetLevel(int level) { s_ground12304 = level < 0 || level > 2 ? 0 : level; }
int ps2xGroundFog12304Parse(const char *t)
{
    if (!t)
        return 0;
    while (*t == ' ' || *t == '\t')
        ++t;
    if (t[0] == 'h' || t[0] == 'H' || t[0] == '2')
        return 2;
    if (t[0] == 'l' || t[0] == 'L' || t[0] == '1')
        return 1;
    return 0;
}
const char *ps2xGroundFog12304IniName(int level) { return level == 2 ? "high" : level == 1 ? "low" : "off"; }
const char *ps2xGroundFog12304MenuName(int level) { return level == 2 ? "HIGH" : level == 1 ? "LOW" : "OFF"; }

int ps2xFogLights12305Available(void)
{
    static int v = -1;
    if (v < 0)
        v = env12304("PS2X_12305_OFF", "port 12305: LIGHTS IN FOG");
    return v;
}
int ps2xFogLights12305Level(void) { return s_lights12305; }
void ps2xFogLights12305SetLevel(int level) { s_lights12305 = level == 1 ? 1 : 0; }
int ps2xFogLights12305Parse(const char *t)
{
    if (!t)
        return 0;
    while (*t == ' ' || *t == '\t')
        ++t;
    return (t[0] == '1' || ((t[0] == 'o' || t[0] == 'O') && (t[1] == 'n' || t[1] == 'N'))) ? 1 : 0;
}
const char *ps2xFogLights12305IniName(int level) { return level == 1 ? "on" : "off"; }
const char *ps2xFogLights12305MenuName(int level) { return level == 1 ? "ON" : "OFF"; }
