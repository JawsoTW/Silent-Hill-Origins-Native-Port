/* port 14506: the Options screen's volume sliders are the game's own again (see ps2x_options_14506.h). Plain C. */
#include "ps2x_options_14506.h"
#include "ps2x_options_14502.h"

#include <stdio.h>
#include <stdlib.h>

int ps2xOpt14506On(void)
{
    static int v = -1;
    if (v < 0)
    {
        const char *e = getenv("PS2X_14506_OFF");
        v = e && e[0] == '1' ? 0 : 1;
        if (v && !ps2xOpt14502On())
            v = 0; /* (it changes 14502's Options screen) */
        fprintf(stderr, "[pc] port 14506: OPTIONS: the game's own volume sliders, 0 .. 100 in 1%% steps, no number; SOUND IN BACKGROUND: %s\n",
                v ? "on (PS2X_14506_OFF=1: 14502's sliders)" : "off (PS2X_14506_OFF=1 or PS2X_14502_OFF=1)");
    }
    return v;
}

float ps2xOpt14506KnobX0(void) { return 572.0f; }
float ps2xOpt14506KnobX1(void) { return 675.0f; }
float ps2xOpt14506KnobY(float rowY) { return rowY + 8.0f; }

float ps2xOpt14506Knob(int pct)
{
    if (pct < 0)
        pct = 0;
    if (pct > 100)
        pct = 100;
    return ps2xOpt14506KnobX0() + (ps2xOpt14506KnobX1() - ps2xOpt14506KnobX0()) * (float)pct / 100.0f;
}

int ps2xOpt14506Step(long long heldNs)
{
    if (heldNs >= 2000000000ll)
        return 3;
    if (heldNs >= 1000000000ll)
        return 2;
    return 1;
}
