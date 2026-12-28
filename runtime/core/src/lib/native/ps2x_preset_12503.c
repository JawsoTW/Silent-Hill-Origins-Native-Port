/* port 12503: PRESET and PERFORMANCE OVERLAY (see ps2x_preset_12503.h). Plain C. */
#include "ps2x_preset_12503.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static const int kValues[kPreset12503Count][kPreset12503Fields] = {
    /*            aa up sr sd ao ssr vol fogq aniso rd fps */
    /* HANDHELD */ {1, 1, 1, 0, 0, 0, 0, 0, 2, 0, 60},
    /* BALANCED */ {4, 0, 2, 2, 1, 1, 1, 0, 3, 1, -1},
    /* HIGH     */ {4, 0, 3, 3, 2, 2, 2, 1, 4, 2, -1},
};
static const char *const kKeys[kPreset12503Fields] = {
    "anti_aliasing", "upscaling", "shadow_resolution", "shadow_distance", "ambient_occlusion", "reflections",
    "volumetric_fog", "distance_fog", "texture_filtering", "render_distance", "fps_limit"};

int ps2xPreset12503Available(void)
{
    static int s_on = -1;
    if (s_on < 0)
    {
        const char *e = getenv("PS2X_12503_OFF");
        s_on = (e && e[0] == '1') ? 0 : 1;
        if (!s_on)
            fprintf(stderr, "[pc] port 12503: off (PS2X_12503_OFF=1): no PRESET, no PERFORMANCE OVERLAY\n");
    }
    return s_on;
}

/* port 15000 (12-26: "Get rid of render distance option it doesn't enhance the game."): the presets leave
   RENDER DISTANCE alone (it is always NORMAL now). PS2X_15000_OFF=1: as before */
int ps2xRenderDist15000Gone(void)
{
    static int s_gone = -1;
    if (s_gone < 0)
    {
        const char *e = getenv("PS2X_15000_OFF");
        s_gone = (e && e[0] == '1') ? 0 : 1;
    }
    return s_gone;
}

int ps2xPreset12503Value(int preset, int field)
{
    if (preset < 0 || preset >= kPreset12503Count || field < 0 || field >= kPreset12503Fields)
        return -1;
    if (field == kPreset12503RenderDist && ps2xRenderDist15000Gone()) /* port 15000 */
        return -1;
    return kValues[preset][field];
}

int ps2xPreset12503Match(const int *now)
{
    if (!now || !ps2xPreset12503Available())
        return -1;
    for (int p = 0; p < kPreset12503Count; ++p)
    {
        int match = 1;
        for (int f = 0; f < kPreset12503Fields && match; ++f)
            match = kValues[p][f] < 0 || kValues[p][f] == now[f] || (f == kPreset12503RenderDist && ps2xRenderDist15000Gone()); /* port 15000 */
        if (match)
            return p;
    }
    return -1;
}

const char *ps2xPreset12503MenuName(int preset)
{
    static const char *const kNames[kPreset12503Count] = {"HANDHELD", "BALANCED", "HIGH"};
    return preset >= 0 && preset < kPreset12503Count ? kNames[preset] : "CUSTOM";
}

const char *ps2xPreset12503IniKey(int field)
{
    return field >= 0 && field < kPreset12503Fields ? kKeys[field] : "";
}

static int g_perf;
static const char *const kPerfIni[kPerf12503Count] = {"off", "fps", "graph", "full"};
static const char *const kPerfMenu[kPerf12503Count] = {"OFF", "FPS", "FPS + GRAPH", "FULL"};

int ps2xPerf12503Level(void) { return ps2xPreset12503Available() ? g_perf : 0; }
void ps2xPerf12503SetLevel(int level) { g_perf = level >= 0 && level < kPerf12503Count ? level : 0; }

int ps2xPerf12503Parse(const char *text)
{
    for (int i = 0; text && i < kPerf12503Count; ++i)
        if (strcmp(text, kPerfIni[i]) == 0)
            return i;
    return text && atoi(text) > 0 && atoi(text) < kPerf12503Count ? atoi(text) : 0;
}

const char *ps2xPerf12503IniName(int level) { return kPerfIni[level >= 0 && level < kPerf12503Count ? level : 0]; }
const char *ps2xPerf12503MenuName(int level) { return kPerfMenu[level >= 0 && level < kPerf12503Count ? level : 0]; }

#define PERF_RING 128
static float g_ring[PERF_RING];
static int g_ringAt, g_ringN;

void ps2xPerf12503Frame(float ms)
{
    g_ring[g_ringAt] = ms;
    g_ringAt = (g_ringAt + 1) % PERF_RING;
    if (g_ringN < PERF_RING)
        ++g_ringN;
}

int ps2xPerf12503Recent(float *out, int max)
{
    int n = g_ringN < max ? g_ringN : max;
    for (int i = 0; i < n; ++i)
        out[i] = g_ring[(g_ringAt - n + i + PERF_RING) % PERF_RING];
    return n;
}

/* port 15051 (12-28: "remove the Handheld Balanced and High preset for now and go back to the old recommended
   one, with the same settings we used to have, which is just PS2 and PSP settings mixed and none of the new settings
   ticked"; "Make the recommended the default"): the merged PRESET (14403) is off and the device PRESET line (12503) is
   hidden, in the game and the launcher; GRAPHICS MODE PS2 / PSP / RECOMMENDED is back (RECOMMENDED: the old PS2 + PSP
   mix, PSP GEOMETRY off) and a first start begins in RECOMMENDED. PS2X_15051_OFF=1: as 14403 left it */
int ps2xPresets15051Gone(void)
{
    static int s_gone = -1;
    if (s_gone < 0)
    {
        const char *e = getenv("PS2X_15051_OFF");
        s_gone = (e && e[0] == '1') ? 0 : 1;
        if (s_gone)
            fprintf(stderr, "[pc] port 15051: HANDHELD / BALANCED / HIGH presets taken out; GRAPHICS MODE PS2 / PSP / RECOMMENDED (PS2X_15051_OFF=1: back)\n");
    }
    return s_gone;
}
/* port 14403: PRESET = GRAPHICS MODE + the device presets (see ps2x_preset_12503.h) */
int ps2xMerge14403On(void)
{
    static int s_on = -1;
    if (s_on < 0)
    {
        const char *e = getenv("PS2X_14403_OFF");
        s_on = (e && e[0] == '1') || !ps2xPreset12503Available() || ps2xPresets15051Gone() ? 0 : 1; /* (port 15051) */
        fprintf(stderr, "[pc] port 14403: %s\n", s_on ? "PRESET is one line: PS2, PSP, HANDHELD, BALANCED, HIGH (PS2X_14403_OFF=1: GRAPHICS MODE and PRESET apart)"
                                                    : "GRAPHICS MODE and PRESET are two lines, as before (PS2X_14403_OFF=1)");
    }
    return s_on;
}
const char *ps2xMerge14403Name(int choice)
{
    static const char *const kNames[kMerge14403Count] = {"PS2", "PSP", "HANDHELD", "BALANCED", "HIGH"};
    return choice >= 0 && choice < kMerge14403Count ? kNames[choice] : "CUSTOM";
}
const char *ps2xMerge14403Help(int choice)
{
    static const char *const kHelp[kMerge14403Count] = {
        "PS2: looks like the PS2 version: its rooms, models, flashlight and softening. The graphics lines stay as you set them.",
        "PSP: looks like the PSP version: its rooms, models, lighting and flashlight. The graphics lines stay as you set them.",
        "HANDHELD: PS2 rooms, PSP extras, ENHANCED flashlight; light on battery: FSR, FXAA, low shadows, no extras, 60 fps.",
        "BALANCED: PS2 rooms, PSP extras, ENHANCED flashlight; for most PCs: SMAA, medium shadows, low extras.",
        "HIGH: PS2 rooms, PSP extras, ENHANCED flashlight; everything up: SMAA, high shadows and extras, far view."};
    return choice >= 0 && choice < kMerge14403Count ? kHelp[choice] : "CUSTOM: lines were changed by hand. Pick a preset to set them all.";
}
