/* port 12502: SUBTITLE SIZE, SUBTITLE BACKGROUND, COLOUR HELP (see ps2x_text_12502.h). Plain C. */
#include "ps2x_text_12502.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static int g_level[kText12502Kinds];

static const char *const kIni[kText12502Kinds][5] = {
    {"game", "125", "150", "175", "200"},
    {"off", "light", "dark", 0, 0},
    {"off", "red_green", "blue_yellow", 0, 0},
};
static const char *const kMenu[kText12502Kinds][5] = {
    {"GAME", "125%", "150%", "175%", "200%"},
    {"OFF", "LIGHT", "DARK", 0, 0},
    {"OFF", "RED-GREEN", "BLUE-YELLOW", 0, 0},
};
static const int kCount[kText12502Kinds] = {5, 3, 3};

static int kindOk(int kind) { return kind >= 0 && kind < kText12502Kinds; }

int ps2xText12502Available(void)
{
    static int s_on = -1;
    if (s_on < 0)
    {
        const char *e = getenv("PS2X_12502_OFF");
        s_on = (e && e[0] == '1') ? 0 : 1;
        if (!s_on)
            fprintf(stderr, "[text] port 12502: off (PS2X_12502_OFF=1): subtitles and text as the game draws them\n");
    }
    return s_on;
}

int ps2xText12502Count(int kind) { return kindOk(kind) ? kCount[kind] : 1; }

int ps2xText12502Level(int kind)
{
    if (!kindOk(kind) || !ps2xText12502Available())
        return 0;
    return g_level[kind];
}

void ps2xText12502SetLevel(int kind, int level)
{
    if (!kindOk(kind))
        return;
    if (level < 0 || level >= kCount[kind])
        level = 0;
    g_level[kind] = level;
}

int ps2xText12502Parse(int kind, const char *text)
{
    if (!kindOk(kind) || !text)
        return 0;
    for (int i = 0; i < kCount[kind]; ++i)
        if (strcmp(text, kIni[kind][i]) == 0)
            return i;
    if (kind == kText12502Size) /* "125%" or a number */
    {
        const int n = atoi(text);
        return n >= 190 ? 4 : n >= 165 ? 3 : n >= 140 ? 2 : n >= 115 ? 1 : 0;
    }
    return atoi(text) > 0 && atoi(text) < kCount[kind] ? atoi(text) : 0;
}

const char *ps2xText12502IniName(int kind, int level)
{
    if (!kindOk(kind))
        return "";
    return kIni[kind][level >= 0 && level < kCount[kind] ? level : 0];
}

const char *ps2xText12502MenuName(int kind, int level)
{
    if (!kindOk(kind))
        return "";
    return kMenu[kind][level >= 0 && level < kCount[kind] ? level : 0];
}

float ps2xText12502Scale(void)
{
    static const float kScale[5] = {1.0f, 1.25f, 1.5f, 1.75f, 2.0f};
    return kScale[ps2xText12502Level(kText12502Size)];
}

void ps2xText12502BigBox(const float in[4], float scale, float out[4])
{
    float w = in[2] * scale, h = in[3] * scale;
    const float room = in[2] + 2.0f * (in[0] > 0.0f ? in[0] : 0.0f); /* as wide as the screen's edges allow */
    if (w > room)
        w = room;
    if (w < in[2])
        w = in[2];
    out[0] = in[0] - (w - in[2]) * 0.5f;
    out[2] = w;
    out[1] = in[1] + in[3] - h; /* the bottom stays */
    if (out[1] < 0.0f)
    {
        h += out[1];
        out[1] = 0.0f;
    }
    out[3] = h;
}

float ps2xText12502BackAlpha(float textAlpha)
{
    static const float kAlpha[3] = {0.0f, 110.0f, 190.0f};
    const float a = textAlpha < 0.0f ? 0.0f : textAlpha > 255.0f ? 255.0f : textAlpha;
    return kAlpha[ps2xText12502Level(kText12502Back)] * a / 255.0f;
}

void ps2xText12502Recolour(float *rgb)
{
    const int mode = ps2xText12502Level(kText12502Colour);
    if (mode == 0)
        return;
    const float r = rgb[0], g = rgb[1], b = rgb[2];
    const float hi = r > g ? (r > b ? r : b) : (g > b ? g : b);
    const float lo = r < g ? (r < b ? r : b) : (g < b ? g : b);
    if (hi < 40.0f || hi - lo < 48.0f) /* white, grey, black: never */
        return;
    if (mode == 1) /* RED-GREEN: reds to amber, greens to sky blue (the two stay apart without red / green) */
    {
        if (r >= g && r >= b && r - g >= 48.0f)
        {
            rgb[0] = hi;
            rgb[1] = hi * 0.72f;
            rgb[2] = hi * 0.08f;
        }
        else if (g >= r && g >= b && g - r >= 48.0f)
        {
            rgb[0] = hi * 0.15f;
            rgb[1] = hi * 0.62f;
            rgb[2] = hi;
        }
    }
    else /* BLUE-YELLOW: blues to pink, yellows to red-orange (apart without blue / yellow) */
    {
        if (b >= r && b >= g && b - r >= 48.0f && b - g >= 24.0f)
        {
            rgb[0] = hi;
            rgb[1] = hi * 0.35f;
            rgb[2] = hi * 0.65f;
        }
        else if (r >= b + 48.0f && g >= b + 48.0f && (r > g ? r - g : g - r) < 64.0f)
        {
            rgb[0] = hi;
            rgb[1] = hi * 0.40f;
            rgb[2] = hi * 0.10f;
        }
    }
}
