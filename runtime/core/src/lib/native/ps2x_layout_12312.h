/* port 12312 (12-25): the PC Settings layout changes, shared by the game and the launcher (plain C, header only):
 * "PS2 Softening into effects underneath picture", "Make one weather toggle switch. Ie Weather on/off for both",
 * "Rename video tab into display". PS2X_12312_OFF=1: the old layout (PS2 tab, FALLING ASH + BLOOD RAIN, VIDEO). */
#ifndef PS2X_LAYOUT_12312_H
#define PS2X_LAYOUT_12312_H

#include <stdlib.h>
#include <string.h>

static inline int ps2xLayout12312On(void)
{
    static int on = -1;
    if (on < 0)
    {
        const char *e = getenv("PS2X_12312_OFF");
        on = !(e && *e == '1');
    }
    return on;
}

/* the name a page / tab is shown with (its own name stays, as other ports find pages by it) */
static inline const char *ps2xTabName12312(const char *name)
{
    return name && ps2xLayout12312On() && strcmp(name, "Video") == 0 ? "Display" : name;
}

/* WEATHER on: the level FALLING ASH and BLOOD RAIN both get (11791's HIGH) */
#define PS2X_WEATHER_ON_LEVEL_12312 2

#endif
