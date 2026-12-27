/* port 13101: DIFFICULTY (see ps2x_nightmare_13101.h). Plain C. */
#include "ps2x_nightmare_13101.h"
#include <stdatomic.h>
#include <stdlib.h>
#include <string.h>

static atomic_int g_level;

int ps2xDiff13101Available(void)
{
    static int s_on = -1;
    if (s_on < 0)
    {
        const char *e = getenv("PS2X_13101_OFF");
        s_on = (e != NULL && e[0] == '1') ? 0 : 1;
    }
    return s_on;
}

int ps2xDiff13101Level(void) { return ps2xDiff13101Available() ? atomic_load(&g_level) : kDiff13101Normal; }

void ps2xDiff13101SetLevel(int level)
{
    if (level < 0 || level >= kDiff13101Count)
        level = kDiff13101Normal;
    atomic_store(&g_level, level);
}

int ps2xDiff13101Parse(const char *text)
{
    if (text == NULL)
        return kDiff13101Normal;
    if (strcmp(text, "nightmare") == 0 || strcmp(text, "NIGHTMARE") == 0 || strcmp(text, "1") == 0)
        return kDiff13101Nightmare;
    return kDiff13101Normal;
}

const char *ps2xDiff13101IniName(int level) { return level == kDiff13101Nightmare ? "nightmare" : "normal"; }
const char *ps2xDiff13101MenuName(int level) { return level == kDiff13101Nightmare ? "NIGHTMARE" : "NORMAL"; }

float ps2xDiff13101Factor(int isPlayer)
{
    if (ps2xDiff13101Level() != kDiff13101Nightmare)
        return 1.0f;
    return isPlayer ? 2.0f : 0.5f;
}
