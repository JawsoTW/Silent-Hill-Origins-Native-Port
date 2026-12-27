/* port 14502: the game's OPTIONS screen rearranged (see ps2x_options_14502.h). Plain C. */
#include "ps2x_options_14502.h"
#include "ps2x_volume_12501.h"

#include <stdio.h>
#include <stdlib.h>

int ps2xOpt14502On(void)
{
    static int v = -1;
    if (v < 0)
    {
        const char *e = getenv("PS2X_14502_OFF");
        v = e && e[0] == '1' ? 0 : 1;
        if (v && !ps2xVol12501Available())
            v = 0; /* (its sliders are 12501's levels) */
        fprintf(stderr, "[pc] port 14502: OPTIONS: MUSIC / EFFECTS / CUTSCENE VOLUME sliders and PLAY SOUND IN BACKGROUND; "
                        "no SUBTITLES, VIBRATION or MAP ZOOM there: %s\n",
                v ? "on (PS2X_14502_OFF=1: the screen as before)" : "off (PS2X_14502_OFF=1 or PS2X_12501_OFF=1)");
    }
    return v;
}

float ps2xOpt14502RowY(int row)
{
    if (row < 0)
        row = 0;
    return 125.0f + 27.0f * (float)row; /* the old screen's spacing (SUBTITLES was at 125) */
}
float ps2xOpt14502TrackX0(void) { return 572.0f; }
float ps2xOpt14502TrackX1(void) { return 689.0f; }
float ps2xOpt14502TrackY(int row) { return ps2xOpt14502RowY(row) + 14.0f; }

int ps2xOpt14502PctAt(float x, float x0, float x1)
{
    float f;
    int p;
    if (x1 <= x0)
        return 0;
    f = (x - x0) / (x1 - x0) * 100.0f;
    p = (int)(f + (f >= 0.0f ? 0.5f : -0.5f));
    return p < 0 ? 0 : p > 100 ? 100 : p;
}

int ps2xOpt14502VolKind(int row)
{
    switch (row)
    {
    case kOpt14502Music: return kVol12501Music;
    case kOpt14502Effects: return kVol12501Effects;
    case kOpt14502Cutscene: return kVol12501Cutscene;
    default: return -1;
    }
}
