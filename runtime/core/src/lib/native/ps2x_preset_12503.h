/* port 12503 (12-24, the PC features list: "one-click device presets (Handheld / Balanced / High) plus an
   optional fps / frame-time overlay"): PC SETTINGS > Video > Quick Setup (and the launcher's Video tab):
     PRESET               HANDHELD, BALANCED or HIGH sets the graphics lines below at once; CUSTOM is shown when
                          they match none of the three (nothing is stored: like GRAPHICS MODE it is worked out from the
                          lines themselves). It never touches GRAPHICS MODE, the PSP lines, the flashlight, the
                          renderer, the resolution or anything else.
                            line                 HANDHELD      BALANCED     HIGH
                            ANTI-ALIASING        FXAA          SMAA         SMAA
                            UPSCALING            FSR QUALITY   OFF          OFF
                            SHADOW RESOLUTION    LOW (x2)      MEDIUM (x3)  HIGH (x4)
                            SHADOW DISTANCE      PS2           MEDIUM       HIGH
                            AMBIENT OCCLUSION    OFF           LOW          HIGH
                            REFLECTIONS          OFF           LOW          HIGH
                            VOLUMETRIC FOG       OFF           LOW          HIGH
                            DISTANCE FOG QUALITY ORIGINAL      ORIGINAL     HIGH
                            TEXTURE FILTERING    4X            8X           16X
                            RENDER DISTANCE      NORMAL        X2           X3
                            FPS LIMIT            60            (kept)       (kept)
     PERFORMANCE OVERLAY  OFF (the default; Insert still shows the full counter as before), FPS (a small frame rate
                          corner), FPS + GRAPH (and the last 2 s of frame times as bars: green up to 60 fps, yellow
                          up to 30 fps, red slower), FULL (Insert's whole counter, kept on, and the graph).
   PS2X_12503_OFF=1: no PRESET line effect (it shows CUSTOM, pressing it does nothing) and no overlay. Plain C. */
#ifndef PS2X_PRESET_12503_H
#define PS2X_PRESET_12503_H

#ifdef __cplusplus
extern "C" {
#endif

enum
{
    kPreset12503Aa = 0,   /* the game's g_pcAa8000: 0 off, 1 fxaa, 2 ssaa1.5, 3 ssaa2, 4 smaa */
    kPreset12503Upscale,  /* g_pcUpscale8000: 0 off, 1 fsr_quality, ... */
    kPreset12503ShadowRes, /* 0 ps2 .. 3 x4 */
    kPreset12503ShadowDist, /* 0 original .. 3 high */
    kPreset12503Ao,       /* 0 off, 1 low, 2 high */
    kPreset12503Ssr,
    kPreset12503VolFog,
    kPreset12503FogQ,     /* 0 original, 1 high */
    kPreset12503Aniso,    /* 0 off, 1 2x, 2 4x, 3 8x, 4 16x */
    kPreset12503RenderDist, /* 0 normal, 1 x2, 2 x3, 3 zone */
    kPreset12503Fps,      /* frames a second (0 unlimited), -1 = kept as it is */
    kPreset12503Fields
};
enum { kPreset12503Handheld = 0, kPreset12503Balanced = 1, kPreset12503High = 2, kPreset12503Count = 3 };

int ps2xPreset12503Available(void);
/* the value a preset gives a line (-1: the line is kept as it is) */
int ps2xPreset12503Value(int preset, int field);
/* which preset the lines now match (now[kPreset12503Fields]), -1 = CUSTOM */
int ps2xPreset12503Match(const int *now);
/* port 15000: 1 = no RENDER DISTANCE line, always NORMAL, presets leave it alone (PS2X_15000_OFF=1: 0) */
int ps2xRenderDist15000Gone(void);
const char *ps2xPreset12503MenuName(int preset); /* -1: CUSTOM */
/* the launcher's / sho_pc.ini's word for a preset's value of a line */
const char *ps2xPreset12503IniKey(int field);

/* PERFORMANCE OVERLAY: 0 OFF, 1 FPS, 2 FPS + GRAPH, 3 FULL */
enum { kPerf12503Count = 4 };
int ps2xPerf12503Level(void);
void ps2xPerf12503SetLevel(int level);
int ps2xPerf12503Parse(const char *text);
const char *ps2xPerf12503IniName(int level);
const char *ps2xPerf12503MenuName(int level);
/* the window thread: each shown frame's time (ms), and the last ones, oldest first (returns how many) */
void ps2xPerf12503Frame(float ms);
int ps2xPerf12503Recent(float *out, int max);

/* port 14403 (12-25: "merge presets, and graphics modes. preset psp, ps2, handheld, balanced, high"): GRAPHICS
   MODE and PRESET are one line, PRESET: PS2, PSP (GRAPHICS MODE's two looks, the graphics lines left as they are),
   HANDHELD, BALANCED, HIGH (GRAPHICS MODE's RECOMMENDED look, its PS2 rooms, PSP extras and ENHANCED flashlight, plus
   that preset's graphics lines); CUSTOM when the lines match none. The separate PRESET line goes. A first start
   begins in BALANCED. PS2X_14403_OFF=1: the two lines as before */
enum { kMerge14403Ps2 = 0, kMerge14403Psp = 1, kMerge14403Handheld = 2, kMerge14403Count = 5 };
int ps2xMerge14403On(void);
int ps2xPresets15051Gone(void); /* port 15051: the device presets (HANDHELD / BALANCED / HIGH) taken out */
const char *ps2xMerge14403Name(int choice); /* -1: CUSTOM */
const char *ps2xMerge14403Help(int choice); /* -1: CUSTOM */

#ifdef __cplusplus
}
#endif

#endif
